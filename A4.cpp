#include <iostream>
#include <cstring>

using namespace std;

class MyString {
    private:
        char* str;
        int size;
    public:
        MyString(const char* str);
        MyString(const MyString &ob);
        MyString();
        ~MyString();
        
        bool operator==(const MyString &right) const;
        bool operator!=(const MyString &right) const;
        bool operator>(const MyString &right) const;
        bool operator<(const MyString &right) const;
        MyString &operator+=(const MyString &right);
        
        const char* getString() const;
        int getSize() const;
};

MyString::MyString(const char* str) 
{
    size = strlen(str) + 1;
    this->str = new char[size];
    strcpy(this->str, str);
}

MyString::MyString(const MyString &ob) 
{
    size = ob.size;
    this->str = new char[size];
    strcpy(this->str, ob.str);
}

MyString::MyString() 
{
    size = 1;
    this->str = new char[size];
    this->str[0] = '\0'; //to strcpy(this->str, '\0') einai la8os
}


MyString::~MyString() 
{
    delete[] str;
}

bool MyString::operator==(const MyString &right) const 
{
    return strcmp(this->str, right.str) == 0;
}

bool MyString::operator!=(const MyString &right) const 
{
    return strcmp(this->str, right.str) != 0;
}

bool MyString::operator>(const MyString &right) const 
{
    return strcmp(this->str, right.str) > 0;
}

bool MyString::operator<(const MyString &right) const 
{
    return strcmp(this->str, right.str) < 0;
}

MyString &MyString::operator+=(const MyString &right) 
{
	int newSize = strlen(right.str) + strlen(str) - 1;
	
	char* temp;
	temp = new char [strlen(str)+ 1];
	strcpy(temp, str);
	delete [] str;
	
	str = new char [newSize];
	strcpy(str, temp);
	strcat(str, right.str);
    size = newSize;
    
    return *this;
}

const char* MyString::getString() const 
{
    return this->str;
}

int MyString::getSize() const 
{
    return strlen(this->str);
}

int main() {
    MyString str1("Hello");
    MyString str2("W");
    MyString str3("World");
    
    MyString str0;
    MyString strcopy(str1);
    
    cout << "str1 has size: " << str1.getSize() << endl;
    cout << "str1 is: " << str1.getString() << endl;
    
    cout << "str1 == str2: " << (str1 == str2) << endl;
    cout << "str1 == strcopy: " << (str1 == strcopy) << endl;
    
    cout << "str1 != str2: " << (str1 != str2) << endl;
    cout << "str1 != strcopy: " << (str1 != strcopy) << endl;

    cout << "str1 < str2: " << (str1 < str2) << endl;
    cout << "str1 > str2: " << (str1 > str2) << endl;
    
    str1 += str2;
    cout << "str1 after concatenation: " << str1.getString() << endl;
    cout << "str1 size after concatenation: " << str1.getSize() << endl;

    return 0;
}

