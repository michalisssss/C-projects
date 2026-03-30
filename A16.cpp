#include <iostream>

using namespace std;

template <typename T>
class MyVector {
private:
    T* arr;          // Δείκτης στα δεδομένα του vector
    int capacity;    // Συνολική χωρητικότητα του vector
    int size;        // Πραγματικός αριθμός στοιχείων

    void resize() 
	{
        capacity *= 2; // Διπλασιασμός της χωρητικότητας
        T* newArr = new T[capacity];
        for (int i = 0; i < size; ++i) {
            newArr[i] = arr[i]; // Αντιγραφή των δεδομένων
        }
        delete[] arr; // Απελευθέρωση της παλιάς μνήμης
        arr = newArr;
    }

public:
    MyVector() 
	{
    	size = 0;
    	capacity = 2;
        arr = new T [capacity];
    }

    ~MyVector() 
	{
        delete[] arr;
    }

    void push_back(const T& value) {
        if (size == capacity) 
		{
            resize(); // Αν η μνήμη έχει γεμίσει, αναδιάταξη του πίνακα
        }
        arr[size] = value;
        size++;
    }

    T& operator[](int i) {
        if (i < 0 || i >= size) 
		{
            throw "Index out of bounds"; // Χειρισμός λαθών με exception
        }
        return arr[i];
    }

    int getSize() const {
        return size;
    }
};

class MyClass {
private:
    int id;
    string name;

public:
    MyClass() : id(0), name("Unnamed") {}  // Default constructor

    MyClass(int id, string name) : id(id), name(name) {}

    void display() const {
        cout << "ID: " << id << ", Name: " << name << endl;
    }
};


int main() {
    try {
        MyVector<MyClass> myVec;

        // Προσθήκη αντικειμένων της κλάσης MyClass στο MyVector
        myVec.push_back(MyClass(1, "Alice"));
        myVec.push_back(MyClass(2, "Bob"));
        myVec.push_back(MyClass(3, "Charlie"));

        // Ανάκτηση και εμφάνιση των στοιχείων
        for (int i = 0; i < myVec.getSize(); ++i) {
            myVec[i].display();
        }

        // Δοκιμή πρόσβασης εκτός ορίων
        myVec[3].display(); // Αυτό θα ρίξει εξαίρεση

    } catch (const char* msg) {
        cerr << "Error: " << msg << endl;
    }

    return 0;
}
