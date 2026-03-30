#include <iostream>
#include <vector>

using namespace std;

template <typename T>
class MyStack {
private:
    vector<T> S; // Η εσωτερική αποθήκη της στοίβας

public:
    // Εισαγωγή στοιχείου στην κορυφή της στοίβας
    void push(const T &e) {
        S.push_back(e);
    }

    // Εξαγωγή στοιχείου από την κορυφή της στοίβας
    void pop() {
        if (!S.empty()) {
            S.pop_back();
        } else {
            throw "Stack is empty";
        }
    }

    // Επιστροφή του μεγέθους της στοίβας
    int getSize() const {
        return S.size();
    }

};

// Συνάρτηση δημιουργίας αντιγράφου στοίβας
template <typename T>
MyStack<T> createStackCopy(const MyStack<T> &stack) {
    MyStack<T> copyStack = stack;  // Η αυτόματη αντιγραφή γίνεται εδώ
    return copyStack;
}

int main() {
    try {
        // Δημιουργία και χρήση στοίβας με ακέραια στοιχεία
        MyStack<int> stack1;

        // Εισαγωγή στοιχείων στη στοίβα
        stack1.push(10);
        stack1.push(20);
        stack1.push(30);

        // Δημιουργία αντιγράφου της στοίβας
        MyStack<int> stack2 = createStackCopy(stack1);

        // Εκτύπωση του μεγέθους της αρχικής στοίβας
        cout << "Original stack size: " << stack1.getSize() << endl;

        // Εκτύπωση του μεγέθους της αντιγραμμένης στοίβας
        cout << "Copied stack size: " << stack2.getSize() << endl;

        // Αφαίρεση στοιχείου από την αρχική στοίβα
        stack1.pop();
        cout << "Original stack size after pop: " << stack1.getSize() << endl;

        // Εκτύπωση του μεγέθους της αντιγραμμένης στοίβας μετά την αφαίρεση από την αρχική στοίβα
        cout << "Copied stack size after pop on original stack: " << stack2.getSize() << endl;

    } catch (const char* e) {
        cerr << "Error: " << e << endl;
    }

    return 0;
}

