#include <iostream>
#include <list>
#include <string>
#include <cstdlib>
using namespace std;

// Βασική κλάση για κοινή λειτουργικότητα
class Animal {
public:
    
    // Εικονικός καταστροφέας
    virtual ~Animal() {
        // Καταστροφέας, αλλά χωρίς ειδική υλοποίηση
    }
};

// Κλάση για το είδος πουλιού
class Bird : public Animal {
private:
    string name;
    string color;
public:
    Bird(string n, string c) : name(n), color(c) {}


    string getName() const {
        return name;
    }

    string getColor() const {
        return color;
    }
};

// Κλάση για το είδος ψαριού
class Fish : public Animal {
private:
    string name;
    int fins;
public:
    Fish(string n, int f) : name(n), fins(f) {}

    string getName() const {
        return name;
    }

    int getFins() const {
        return fins;
    }
};

// Υπερφόρτωση του τελεστή << για να εμφανίζει τα ονόματα των ειδών ψαριού
ostream& operator<<(ostream& os, const list<Animal*>& animals) {
    for (list<Animal*>::const_iterator it = animals.begin(); it != animals.end(); ++it) {
        Fish* fish = dynamic_cast<Fish*>(*it);
        if (fish) 
		{
            os << fish->getName() << endl;
        }
    }
    return os;
}

int main() {
	system("chcp 1253");
    // Δημιουργία λίστας που περιλαμβάνει πουλιά και ψάρια
    list<Animal*> animals;

    // Προσθήκη πουλιών στη λίστα
    Bird* sparrow = new Bird("Σπουργίτι", "Καφέ");
    Bird* eagle = new Bird("Αετός", "Χρυσός");

    animals.push_back(sparrow);
    animals.push_back(eagle);

    // Προσθήκη ψαριών στη λίστα
    Fish* salmon = new Fish("Σολομός", 6);
    Fish* trout = new Fish("Πέστροφα", 7);

    animals.push_back(salmon);
    animals.push_back(trout);

    // Εμφάνιση των ονομάτων των ψαριών στη λίστα
    cout << "\nΟνόματα των ψαριών στη λίστα:\n";
    cout << animals;

    // Απελευθέρωση της μνήμης
    for (list<Animal*>::iterator it = animals.begin(); it != animals.end(); ++it) {
        delete *it;
    }

    return 0;
}

