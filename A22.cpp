#include <iostream>
#include <cstring>
#include <list>
#include <algorithm>

using namespace std;

class MyString {
private:
    list<char> str;

public:
    // Κατασκευαστές
    MyString();  // Κενή συμβολοσειρά
    MyString(const char* str);  // Από C-string
    MyString(const MyString &ob);  // Αντιγραφή από άλλο αντικείμενο MyString

    // Υπερφόρτωση τελεστών
    bool operator==(const MyString &right) const;
    bool operator<(const MyString &right) const;

    // Επιστροφή C-string
    const char* getC_str() const;

};

// Προεπιλεγμένος κατασκευαστής - Κενή συμβολοσειρά
MyString::MyString() 
{
    str.push_back('\0');
}

MyString::MyString(const char* str) {
    for (int i = 0; i < strlen(str) + 1; i++) 
	{
        this->str.push_back(str[i]);
    }
}

// Κατασκευαστής αντιγραφής
MyString::MyString(const MyString &ob) {
	for (auto it = ob.str.begin(); it != ob.str.end(); ++it) {
        this->str.push_back(*it);
    }
    //str = ob.str; enallaktika to opoio doulevei kai gia vector
}

// Υπερφόρτωση τελεστή ==
bool MyString::operator==(const MyString &right) const {
    return str == right.str;
}

// Υπερφόρτωση τελεστή < gia thn taksinomhsh
bool MyString::operator<(const MyString &right) const {
    return str < right.str;
}

// Επιστροφή ως C-string
const char* MyString::getC_str() const {
    char* cstr = new char[str.size()];
    int i = 0;
 	for (auto it = str.begin(); it != str.end(); it++, i++) 
	 {
        cstr[i] = *it;
    }
    return cstr;
}

// συνάρτηση για ταξινόμηση
void sortMyStrings(MyString arr[], int size)
{
	sort(arr, arr+size); // arxh, telos
}
    
// Κύρια συνάρτηση για δοκιμή
int main() {
    MyString arr[] = { "Banana", "Apple", "Cherry", "Date" };
    int size = sizeof(arr) / sizeof(arr[0]);

    sortMyStrings(arr, size); 

    for (int i = 0; i < size; ++i) {
        cout << arr[i].getC_str() << endl;
    }

    return 0;
}

