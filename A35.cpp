#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <set>

using namespace std;

class UString {
private:
    char* str;
    int length;

public:
    // Κατασκευαστής με παράμετρο μήκος
    UString(int len) {
        length = len;
        str = new char[length + 1]; // +1 για το null terminator
        for (int i = 0; i < length; ++i) {
            str[i] = 'A' + (rand() % 26); // Τυχαίος κεφαλαίος χαρακτήρας
        }
        str[length] = '\0'; // null terminator
    }

    // Destructor
    ~UString() 
	{
        delete[] str;
    }

    // Αντιγραφή (Copy constructor)
    UString(const UString& other) {
        length = other.length;
        str = new char[length + 1];
        strcpy(str, other.str);
    }

    // Λήψη μήκους
    int getLength() const 
	{
        return length;
    }

    // Λήψη της συμβολοσειράς
    const char* getStr() const 
	{
        return str;
    }

    // Υπερφόρτωση του τελεστή < για χρήση σε std::set
    bool operator<(const UString& other) const 
	{
        return strcmp(this->str, other.str) < 0;
    }
};

// Υπερφόρτωση του τελεστή << για εκτύπωση
ostream& operator<<(ostream& left, const UString& ustr) 
{    
    left << ustr.getStr();
    return left;
}
    
// Συνάρτηση για τη δημιουργία της συλλογής N αντικειμένων UString
set<UString> createCollection(int N, int K) {
    set<UString> collection;

    while (collection.size() < N) {
        collection.insert(UString(K));
    }

    return collection;
}

// Συνάρτηση για την εκτύπωση της συλλογής
void printCollection(const set<UString>& collection, ostream &os) 
{
    for (auto it = collection.begin(); it != collection.end(); ++it) 
	{
        os << *it << endl;  // Χρήση του υπερφορτωμένου τελεστή << για εκτύπωση
    }
}

int main() {
    srand(time(0)); // Αρχικοποίηση του random number generator

    int N, K;
    cout << "Enter N (number of UStrings): ";
    cin >> N;
    cout << "Enter K (max length of each UString): ";
    cin >> K;

    set<UString> collection = createCollection(N, K);
    printCollection(collection, cout);

    return 0;
}

