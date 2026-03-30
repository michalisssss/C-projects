#include <iostream>
#include <vector>
#include <list>
#include <cstring>

using namespace std;

// Κλάση με τα χαρακτηριστικά char*, string, float
class MyClass {
private:
    char* cstr;
    string str;
    float number;

public:
    // Προεπιλεγμένος κατασκευαστής
    MyClass()
	{
		cstr = new char[1];
        cstr[0] = '\0';  // Initialize as an empty string
        str = "";
		number = 0.0f;
    }

    // Κατασκευαστής με παραμέτρους
    MyClass(const char* cstr, const string& str, float number) 
	{
        // Έλεγχος αν το string περιέχει μόνο κεφαλαία λατινικά γράμματα
        for (char c : str) {
            if (c < 'A' || c > 'Z') 
			{
                throw "String must contain only uppercase Latin letters.";
            }
        }

        // Έλεγχος αν το float είναι μη αρνητικός αριθμός
        if (number < 0) 
		{
            throw "Float number must be non-negative.";
        }

        // Αντιγραφή των τιμών στις μεταβλητές μέλη
        this->cstr = new char[strlen(cstr) + 1];
        strcpy(this->cstr, cstr);
        this->str = str;
        this->number = number;
    }

    // Αντιγραφή constructor
    MyClass(const MyClass& other) 
	{
        cstr = new char[strlen(other.cstr) + 1];
        strcpy(cstr, other.cstr);
        str = other.str;
        number = other.number;
    }

    // Copy Assignment Operator - good practice for using char*
    MyClass& operator=(const MyClass& other) 
	{
        if (this == &other) return *this;  // Self-assignment check

        delete[] cstr;  // Αποδέσμευση της υπάρχουσας μνήμης

        cstr = new char[strlen(other.cstr) + 1];
        strcpy(cstr, other.cstr);
        str = other.str;
        number = other.number;

        return *this;
    }

    // Destructor
    ~MyClass() {
        delete[] cstr;
    }

    void print() const {
        cout << "C-String: " << cstr << ", String: " << str << ", Float: " << number << endl;
    }
};

// Template συνάρτηση για μετατροπή πίνακα σε vector
template <typename T>
vector<T> arrayToVector(T* arr, int N) {
    vector<T> v;
    for (int i = 0; i < N; ++i) {
        v.push_back(arr[i]);
    }
    return v;
}

// Template συνάρτηση για μετατροπή vector σε list
template <typename T>
list<T> vectorToList(const vector<T>& v) {
    list<T> l;
    for (size_t i = 0; i < v.size(); ++i) {
        l.push_back(v[i]);
    }
    return l;
}

// Template συνάρτηση για μετατροπή list σε πίνακα
template <typename T>
T* listToArray(const list<T>& l) {
    int N = l.size();
    T* arr = new T[N];
    int i = 0;
    for (auto it = l.begin(); it != l.end(); ++it, ++i) {
        arr[i] = *it;
    }
    return arr;
}

// Συνάρτηση main για επίδειξη
int main() {
    try {
        // Δημιουργία πίνακα MyClass αντικειμένων
        MyClass arr[3];
        arr[0] = MyClass("HELLO", "WORLD", 1.23f);
        arr[1] = MyClass("GOODBYE", "EVERYONE", 4.56f);
        arr[2] = MyClass("THANKS", "ALL", 7.89f);
        int N = 3;

        cout << "Array:" << endl;
        for (int i = 0; i < N; ++i) {
            arr[i].print();
        }

        // Μετατροπή πίνακα σε vector
        vector<MyClass> v = arrayToVector(arr, N);
        cout << "Array to Vector:" << endl;
        for (int i = 0; i < v.size(); ++i) {
            v[i].print();
        }

        // Μετατροπή vector σε list
        list<MyClass> l = vectorToList(v);
        cout << "Vector to List:" << endl;
        for (auto it = l.begin(); it != l.end(); ++it) {
            it->print();
        }

        // Μετατροπή list σε πίνακα
        MyClass* arrFromList = listToArray(l);
        cout << "List to Array:" << endl;
        for (int i = 0; i < N; ++i) {
            arrFromList[i].print();
        }

        // Αποδέσμευση της μνήμης που δεσμεύθηκε δυναμικά
        delete[] arrFromList;
    }
    catch (const char* e) {
        cerr << "Error: " << e << endl;
    }

    return 0;
}

