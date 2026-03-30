#include <iostream>
#include <vector>
#include <cstdlib>
#include <cstring>

using namespace std;

// Template class Queue
template <typename T>
class MyQueue {
    private:
        vector<T> Q;
    public:
        void enqueue(const T &e) {
            Q.push_back(e);
        }

        T dequeue() {
            if (!Q.empty()) {
                T frontElement = Q.front();  // Αποθηκεύουμε το πρώτο στοιχείο
                Q.erase(Q.begin());          // Αφαιρούμε το πρώτο στοιχείο
                return frontElement;         // Επιστρέφουμε το πρώτο στοιχείο
                
                /*
                reverse(Q.begin(), Q.end());
                T frontElement = Q.back();
                Q.pop_back();
                reverse(Q.begin(), Q.end();
                return frontElement;
                */
            }
            else
            	cerr << "Q is empty";
        }

        int getSize() const {
            return Q.size();
        }

        bool operator==(const MyQueue<T> &other) const {
            return Q == other.Q;
        }
};

class MyClass {
    private:
        int num;
        char* str;
    public:
        MyClass(int num, const char* in_str)
		{
			this->num = num;
			str = new char [strlen(in_str) + 1];
			strcpy(str, in_str);
		 }

        bool operator==(const MyClass &ob) const {
            return (num == ob.num && strcmp(str, ob.str) == 0);
        }

        int getNum() const {
            return num;
        }

        string getStr() const {
            return str;
        }
};

ostream &operator<<(ostream &left, const MyClass &right) {
    left << right.getNum() << " " << right.getStr();
    return left;
}

int main() {
	system("chcp 1253");
    MyQueue<MyClass> queue1;
    MyQueue<MyClass> queue2;

    MyClass obj1(1, "Hello");
    MyClass obj2(2, "World");
    MyClass obj3(3, "Queue");

    // Προσθήκη αντικειμένων στην ουρά
    queue1.enqueue(obj1);
    queue1.enqueue(obj2);
    queue1.enqueue(obj3);

    queue2.enqueue(obj1);
    queue2.enqueue(obj2);
    queue2.enqueue(obj3);

    // Εμφάνιση μεγέθους της ουράς
    cout << "Μέγεθος της ουράς 1: " << queue1.getSize() << endl;

    // Έλεγχος ισότητας μεταξύ των δύο ουρών
    if (queue1 == queue2) {
        cout << "Οι δύο ουρές είναι ίσες" << endl;
    } else {
        cout << "Οι δύο ουρές δεν είναι ίσες" << endl;
    }

    MyClass item = queue1.dequeue();
    cout << "Εξαγωγή στοιχείου: " << item << endl;

    // Έλεγχος ισότητας μεταξύ των δύο ουρών
    if (queue1 == queue2) {
        cout << "Οι δύο ουρές είναι ίσες" << endl;
    } else {
        cout << "Οι δύο ουρές δεν είναι ίσες" << endl;
    }

    return 0;
}

