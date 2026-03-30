#include <iostream>
#include <vector>

using namespace std;

class Person {
protected:
    string name;
    int age;
public:
    Person(string name, int age) : name(name), age(age) {
        cout << "Person constructor called for " << name << endl;
    }
    virtual ~Person() {
        cout << "Person destructor called for " << name << endl;
    }
    
    virtual void print() const
	{
		cout << "Name: " << name << "\nAge: " << age << endl;
	}
};

class Student : public Person {
private:
    int AM;
public:
    Student(string name, int age, int AM) : Person(name, age), AM(AM) {
        cout << "Student constructor called for " << name << endl;
    }
    ~Student() {
        cout << "Student destructor called for " << name << endl;
    }
    
    void print() const {
        cout << "Name: " << name << "\nAge: " << age << "\nAM: " << AM << endl;
    }
};

class Teacher : public Person {
private:
    string profession;
public:
    Teacher(string name, int age, string profession) : Person(name, age), profession(profession) {
        cout << "Teacher constructor called for " << name << endl;
    }
    ~Teacher() {
        cout << "Teacher destructor called for " << name << endl;
    }
    
    void print() const {
        cout << "Name: " << name << "\nAge: " << age << "\nProfession: " << profession << endl;
    }
};

int main() {
    vector<Person*> people;
    
    people.push_back(new Student("Alice", 20, 12345));
    people.push_back(new Teacher("Dr. Smith", 45, "Mathematics"));
    people.push_back(new Student("Bob", 22, 67890));

    // Εκτύπωση όλων των αντικειμένων χρησιμοποιώντας κλασικό for loop
    for (int i = 0; i < people.size(); ++i) 
	{
        people[i]->print();
        cout << endl;
    }

    // Καταστροφή των αντικειμένων και καθαρισμός μνήμης
    for (int i = 0; i < people.size(); ++i) 
	{
        delete people[i];
    }
    people.clear();
    
    return 0;
}

