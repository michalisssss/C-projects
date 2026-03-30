#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

class HugeInt {
private:
    unsigned int Size;
    char *Digits;

public:
    // General Constructor
    HugeInt(const char* digits);

    // Copy Constructor
    HugeInt(const HugeInt& other);

    // Destructor
    ~HugeInt();

    // Comparison Operator for sorting
    bool operator<(const HugeInt& other) const;

    // Print function
    void print() const;
};

// General Constructor definition
HugeInt::HugeInt(const char* digits) 
{
    Size = strlen(digits);
    Digits = new char[Size + 1];
    for (unsigned int i = 0; i < Size; ++i) 
    {
        Digits[i] = digits[Size - 1 - i];
    }
    Digits[Size] = '\0';
}

// Copy Constructor definition
HugeInt::HugeInt(const HugeInt& other) 
{
    Size = other.Size;
    Digits = new char[Size + 1];
    strcpy(Digits, other.Digits);
}

// Destructor definition
HugeInt::~HugeInt() 
{
    delete[] Digits;
}

// Comparison Operator for sorting definition
bool HugeInt::operator<(const HugeInt& other) const 
{
    if (Size != other.Size) 
    {
        return Size < other.Size;
    }
    for (int i = Size - 1; i >= 0; --i) 
    {
        if (Digits[i] != other.Digits[i]) 
        {
            return Digits[i] < other.Digits[i];
        }
    }
    return false;
}

// Print function definition
void HugeInt::print() const 
{
    for (int i = Size - 1; i >= 0; --i) 
    {
        cout << Digits[i];
    }
    cout << endl;
}

// Sort function using std::sort
void Sort(vector<HugeInt> &arr)
{
    sort(arr.begin(), arr.end());
}

int main() 
{
    vector<HugeInt> arr;

    // Create HugeInt objects and add them to the vector using push_back
    HugeInt num1("123");
    HugeInt num2("23");
    HugeInt num3("3");

    arr.push_back(num1);
    arr.push_back(num2);
    arr.push_back(num3);

    cout << "Before sorting:" << endl;
    for (const HugeInt& i : arr) // enallaktika me auto it
    {
        i.print();
    }

    Sort(arr);

    cout << "After sorting:" << endl;
    for (const HugeInt& i : arr) 
    {
        i.print();
    }

    return 0;
}

