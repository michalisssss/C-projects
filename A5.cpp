#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

// Κλάση που αναπαριστά ένα λήμμα λεξικού
class Lemma {
private:
    string term;
    string meaning;

public:
    Lemma(string t, string m);

    string getTerm() const;
    string getMeaning() const;
    
	bool operator<(const Lemma &right);
};

bool Lemma::operator<(const Lemma &right)
{
	return term < right.term;	
}

Lemma::Lemma(string t, string m)
{
	term = t;
	meaning = m;
}

string Lemma::getMeaning() const
{
	return meaning;
}

string Lemma::getTerm() const
{
	return term;
}

ostream &operator<<(ostream &left, const Lemma &right)
{
	left << right.getTerm() << ": " << right.getMeaning();
	return left;
}

class Dictionary {
	private:
		vector<Lemma> lemmas;
	public:
		void addLemma(const Lemma &e);
		void eraseLemma(const string &term);
		Lemma getLemma(const string &term);
		void toTxt(const string &filename);
		void fromTxt(const string &filename);
		vector<string> sortedList();
		
};

void Dictionary::addLemma(const Lemma &e)
{
	lemmas.push_back(e);
}

void Dictionary::eraseLemma(const string &term)
{
	for(vector<Lemma>::const_iterator it = lemmas.begin(); it!= lemmas.end(); it++)
	{
		if(it->getTerm() == term)
		{
			lemmas.erase(it);
		}
	}
}

Lemma Dictionary::getLemma(const string &term)
{
	for(vector<Lemma>::const_iterator it = lemmas.begin(); it!= lemmas.end(); it++)
	{
		if(it->getTerm() == term)
		{
			return *it;
		}
	}
}

void Dictionary::toTxt(const string &filename)
{
	fstream writer(filename.c_str(), ios::out);
	
	if(!writer.is_open())
	{
		cout << "error opening file";
	}
	
	for(vector<Lemma>::const_iterator it = lemmas.begin(); it != lemmas.end(); it++)
	{
		writer << it->getTerm() << ": " << it->getMeaning() << endl;
	}
	
	writer.close();
}

void Dictionary::fromTxt(const string &filename)
{
	fstream reader(filename.c_str(), ios::in);
	
	if(!reader.is_open())
	{
		cout << "error opening file";
	}
	string line;
	while(getline(reader, line))
	{
		istringstream iss(line);
		string t;
		string m;
		
		getline(iss, t, ':');
		
		getline(iss, m);
		
		lemmas.push_back(Lemma(t, m));	
	}
	reader.close();
}

vector<string> Dictionary::sortedList()
{
	vector<string> terms;
	
	for(auto it = lemmas.begin(); it!= lemmas.end(); it++)
	{
		terms.push_back(it->getTerm());
	}
	sort(terms.begin(), terms.end());
	
	return terms;
}

// Συνάρτηση main για επίδειξη της λειτουργικότητας
int main() {
    Dictionary dict;

    // Προσθήκη λημμάτων
    dict.addLemma(Lemma("apple", "a fruit"));
    dict.addLemma(Lemma("banana", "another fruit"));
    dict.addLemma(Lemma("zebra", "an animal"));

    // Διαγραφή λήμματος
	dict.eraseLemma("banana");
	
    cout << dict.getLemma("apple") << endl;;
    
    dict.toTxt("dictionary.txt");
    
    // Επαναφόρτωση λεξικού από αρχείο
    Dictionary newDict;
    newDict.fromTxt("dictionary.txt");

	    // Εκτύπωση λημμάτων
    vector<string> terms = dict.sortedList();
    cout << "Sorted terms in dictionary:" << endl;
    for (size_t i = 0; i < terms.size(); ++i) {
        cout << terms[i] << endl;
    }

    return 0;
}

