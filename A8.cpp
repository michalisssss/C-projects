#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

template <typename T>
class Stack {
    private:
        vector<T> S;
    public:
        Stack() { }
        ~Stack() { }
        
        void Push(const T &e) {
            S.push_back(e);
        }
        
        T Pop() {
            if(!S.empty()) {
                T result = S.back(); // Get last element
                S.pop_back();        // Remove last element
                return result;
            } else {
                cerr << "Stack is empty - can't pop" << endl;
                throw "Attempted to pop from an empty stack.";
            }
        }
        
        int getSize() const {
            return S.size();
        }
        
        void toTxt(const string &filename) {
            fstream writer(filename, ios::out);
            if(!writer.is_open()) {
                cerr << "Error opening file" << endl;
                return;
            }
            
            for(int i = 0; i < S.size(); i++) {
                writer << S[i].getNumb() << " " << S[i].getName() << endl;
            }
        }
};

class Element {
    private:
        float numb;
        string name;
    public:
        Element(float numb, const string& name);
        ~Element();
        float getNumb() const;
        string getName() const;
};

Element::Element(float numb, const string& name) : numb(numb), name(name) 
{
    // Constructor body
}

Element::~Element()
{
    // Destructor body
}

float Element::getNumb() const
{
    return numb;
}

string Element::getName() const
{
    return name;
}

int main()
{
    Stack<Element> st1;
    
    st1.Push(Element(1.2, "George1"));
    st1.Push(Element(2.3, "George2"));
    st1.Push(Element(3.1, "George3"));
    
    cout << "Stack size after pushes: " << st1.getSize() << endl;
    
    Element poppedElement = st1.Pop();
    cout << "Popped Element: " << poppedElement.getNumb() << ", " << poppedElement.getName() << endl;
    
    cout << "Stack size after pop: " << st1.getSize() << endl;
    
    return 0;
}

