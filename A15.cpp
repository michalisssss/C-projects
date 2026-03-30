#include <iostream>
#include <list>
#include <cstring>

using namespace std;

template <typename T>
class MyVector {
private:
    list<T> V;

public:
    // Κατασκευαστής
    MyVector() {}

    // Καταστροφέας
    ~MyVector() {}

    void pushback(const T &e);
    void erasee(int i);
    T& operator[](int i);
};

template <typename T>
void MyVector<T>::pushback(const T &e) {
    V.push_back(e);
}

template <typename T>
void MyVector<T>::erasee(int i) {
    if (i < 0 || i >= V.size()) {
        throw "Index out of range";
    }
    auto it = V.begin();  // Χρησιμοποιούμε τον explicit τύπο iterator
    advance(it, i);  // Προχωρούμε τον iterator στη θέση i
    it = V.erase(it);     // Διαγράφουμε το στοιχείο σε αυτή τη θέση
}

template <typename T>
T& MyVector<T>::operator[](int i) {
    if (i < 0 || i >= V.size()) {
        throw "Index out of range";
    }
    auto it = V.begin();  // Χρησιμοποιούμε τον explicit τύπο iterator
    advance(it, i);  // Προχωρούμε τον iterator στη θέση i
    return *it;      // Επιστρέφουμε το στοιχείο που βρίσκεται στη θέση i
}

class Test {
private:
    char* name;
    float real;

public:
    // Κατασκευαστής
    Test(const char* in_name, float in_real) {
    	real = in_real;
        name = new char [strlen(in_name) + 1];
        strcpy(name, in_name);
    }
    
    // Αντιγραφέας κατασκευαστής
    Test(const Test& other) {
        real = other.real;
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
    }

    // Καταστροφέας
    ~Test() {
        delete [] name;
    }

    void display() const {
        cout << "Name: " << name << ", Real: " << real << endl;
    }
};

int main() {
    try {
        MyVector<Test> vec;

        // Προσθήκη αντικειμένων στο MyVector
        vec.pushback(Test("Object1", 1.1));
        vec.pushback(Test("Object2", 2.2));
        vec.pushback(Test("Object3", 3.3));

        // Εμφάνιση όλων των αντικειμένων
        cout << "Initial vector content:" << endl;
        for (int i = 0; i < 3; i++) {
            vec[i].display();
        }

        // Διαγραφή δεύτερου αντικειμένου
        vec.erasee(1);

        // Εμφάνιση περιεχομένων μετά τη διαγραφή
        cout << "\nVector content after deletion:" << endl;
        for (int i = 0; i < 2; i++) {
            vec[i].display();
        }

        // Δοκιμή εκτός ορίων πρόσβασης για να προκληθεί εξαίρεση
        cout << "\nAttempting to access an out-of-range index:" << endl;
        vec[5].display();  // Αυτό θα προκαλέσει εξαίρεση

    } catch (const char* e) {
        cout << "Exception caught: " << e << endl;
    }

    return 0;
}

