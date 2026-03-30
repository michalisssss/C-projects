#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

class MyString {
private:
    char* str;

public:
    // Constructors
    MyString(const char* str = "");  // Default and parameterized constructor
    MyString(const MyString& other);  // Copy constructor
    MyString& operator=(const MyString& other);  // Copy assignment operator
    ~MyString();  // Destructor

    int getLen() const;
    bool operator==(const MyString& right) const;
    bool operator<(const MyString& right) const;
    vector<MyString> simpleSplit(char delimiter) const;

    // Method to get the C-string	
	const char* getCString() const;
};

const char* MyString::getCString() const 
{
    return str;
}
    
// Implementations
MyString::MyString(const char* str) 
{
    this->str = new char[strlen(str) + 1];
    strcpy(this->str, str);
}

MyString::MyString(const MyString& other) 
{	
    str = new char[strlen(other.str) + 1];
    strcpy(str, other.str);
}

MyString& MyString::operator=(const MyString& other) 
{
    if (this != &other) 
	{
        if(str != NULL) delete[] str;
        str = new char[strlen(other.str) + 1];
    	strcpy(str, other.str);
    }
    return *this;
}

MyString::~MyString() 
{
    delete[] str;
}

int MyString::getLen() const 
{
    return strlen(str);
}

bool MyString::operator==(const MyString& right) const 
{
    return strcmp(this->str, right.str) == 0;
}

bool MyString::operator<(const MyString& right) const 
{
    return strcmp(this->str, right.str) < 0;
}

vector<MyString> MyString::simpleSplit(char delimiter) const 
{
    vector<MyString> result;
    char* tempStr = new char[strlen(str) + 1];
    strcpy(tempStr, str);

    char* token = strtok(tempStr, &delimiter);
    while (token != nullptr) 
	{
        result.push_back(MyString(token));
        token = strtok(nullptr, &delimiter);
    }

    delete[] tempStr;
    return result;
}

int main() {
    MyString myStr("ABC,DEFG,H,IJ");

    vector<MyString> segments = myStr.simpleSplit(',');

    for (auto segment : segments) 
	{
        cout << segment.getCString() << endl;
    }

    return 0;
}

