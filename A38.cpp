#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

class MyClass {
private:
    char* str;
    float number;

public:
    // Constructor
    MyClass(const char* s, float n);

    // Copy Constructor
    MyClass(const MyClass &ob);

    // Move Constructor
    MyClass(MyClass&& ob);

    // Copy Assignment Operator
    MyClass& operator=(const MyClass& ob);

    // Move Assignment Operator
    MyClass& operator=(MyClass&& ob);

    // Destructor
    ~MyClass();

    // Less-than operator for sorting
    bool operator<(const MyClass& other) const;

    // Equality operator for searching
    bool operator==(const MyClass& other) const;

    // Helper method for debugging
    void print() const;
};

// Constructor
MyClass::MyClass(const char* s, float n) {
    str = new char[strlen(s) + 1];
    strcpy(str, s);
    number = n;
}

// Copy Constructor
MyClass::MyClass(const MyClass &ob) {
    str = new char[strlen(ob.str) + 1];
    strcpy(str, ob.str);
    number = ob.number;
}

// Move Constructor
MyClass::MyClass(MyClass&& ob) : str(ob.str), number(ob.number) {
    ob.str = nullptr; // Nullify the source's str pointer to prevent double deletion
}

// Copy Assignment Operator
MyClass& MyClass::operator=(const MyClass& ob) {
    if (this != &ob) {
        delete[] str; // Free existing memory
        str = new char[strlen(ob.str) + 1];
        strcpy(str, ob.str);
        number = ob.number;
    }
    return *this;
}

// Move Assignment Operator
MyClass& MyClass::operator=(MyClass&& ob) {
    if (this != &ob) {
        delete[] str; // Free existing memory
        str = ob.str;
        number = ob.number;
        ob.str = nullptr; // Nullify the source's str pointer to prevent double deletion
    }
    return *this;
}

// Destructor
MyClass::~MyClass() {
    delete[] str;
}

// Less-than operator
bool MyClass::operator<(const MyClass& other) const {
    if (number < other.number) {
        return true;
    }
    if (number == other.number) {
        return strcmp(str, other.str) < 0;
    }
    return false;
}

// Equality operator
bool MyClass::operator==(const MyClass& other) const {
    return strcmp(str, other.str) == 0 && number == other.number;
}

// Helper method for debugging
void MyClass::print() const {
    cout << "str: " << str << ", number: " << number << endl;
}

// Template function to search a vector
template <typename T>
int searchVector(const vector<T>& vec, const T& key) {
    for (int i = 0; i < vec.size(); ++i) {
        if (vec[i] == key) {
            return i;
        }
    }
    // enallaktika auto it = find(vec.begin(), vec.end(), key);
    // int index = distance(vec.begin(), it);
    // return index;
    return -1;
}

int main() {
    vector<MyClass> vec;
    vec.push_back(MyClass("HELLO", 3.4f));
    vec.push_back(MyClass("CPP", 2.5f));
    vec.push_back(MyClass("WORLD", 1.2f));

    // Sort the vector
    sort(vec.begin(), vec.end());

    // Output sorted vector
    for (const auto& item : vec) {
        item.print();
    }

    // Search for a specific MyClass object
    MyClass key("CPP", 2.5f);
    int index = searchVector(vec, key);

    // Output the result
    if (index != -1) {
        cout << "Found at index: " << index << endl;
    } else {
        cout << "Not found." << endl;
    }

    return 0;
}

