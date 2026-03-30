#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class BigInt2 {
private:
    vector<int> digits;

public:
    BigInt2();
    BigInt2(int num);

    BigInt2 operator++(int); // Μετααύξηση
    BigInt2 operator+(const BigInt2 &right) const; // Πρόσθεση με άλλο BigInt2
    BigInt2 operator+(int right) const; // Πρόσθεση με ακέραιο
    void print(ostream &os) const;

    // Public methods to access and modify digits without friend
    const vector<int>& getDigits() const { return digits; }
    void addDigit(int digit) { digits.push_back(digit); }
    void clearDigits() { digits.clear(); }
    void reverseDigits() { reverse(digits.begin(), digits.end()); }
};

// Constructor to initialize with 0
BigInt2::BigInt2() 
{
    digits.push_back(0);
}

// Constructor to initialize with an integer
BigInt2::BigInt2(int num) {
    if (num == 0) {
        digits.push_back(0);
    } else {
        while (num > 0) {
            digits.push_back(num % 10);
            num /= 10;
        }
        reverse(digits.begin(), digits.end());
    }
}

// Post-increment operator
BigInt2 BigInt2::operator++(int) {
    BigInt2 temp = *this;
    *this = *this + 1;
    return temp;
}

// Addition operator for adding two BigInt2 objects
BigInt2 BigInt2::operator+(const BigInt2 &right) const {
    BigInt2 result;
    result.digits.clear(); // Clear result digits

    int carry = 0; // Variable to store carry value during addition
    int i = digits.size() - 1; // Index for the left operand (this)
    int j = right.digits.size() - 1; // Index for the right operand

    // Loop through both digit vectors from the end to the beginning
    while (i >= 0 || j >= 0 || carry > 0) {
        int digit1 = (i >= 0) ? digits[i] : 0; // Get digit from left operand or 0 if out of bounds
        int digit2 = (j >= 0) ? right.digits[j] : 0; // Get digit from right operand or 0 if out of bounds
        int sum = digit1 + digit2 + carry; // Calculate sum of digits and carry
        carry = sum / 10; // Determine new carry (sum divided by 10)
        result.digits.push_back(sum % 10); // Store the last digit of the sum in the result
        i--; // Move to the next digit on the left operand
        j--; // Move to the next digit on the right operand
    }

    reverse(result.digits.begin(), result.digits.end()); // Reverse the result to correct digit order
    return result; // Return the final sum as a new BigInt2 object
}

// Addition operator for adding BigInt2 with an integer
BigInt2 BigInt2::operator+(int right) const 
{
    return *this + BigInt2(right);
}

// Print the digits of BigInt2
void BigInt2::print(ostream &os) const {
    for (int digit : digits) {
        os << digit;
    }
}

// Modify the multiply function to use the public methods:
BigInt2 multiply(const BigInt2 &left, int right) {
    BigInt2 result;
    result.clearDigits(); // Clear result digits using the public method

    int carry = 0; // Variable to store carry value during multiplication

    // Loop through the digit vector from the end to the beginning
    for (int i = left.getDigits().size() - 1; i >= 0; --i) 
	{
        int product = left.getDigits()[i] * right + carry; // Multiply current digit by the integer and add carry
        carry = product / 10; // Determine new carry (product divided by 10)
        result.addDigit(product % 10); // Store the last digit of the product in the result using the public method
    }

    // If there's still a carry left, add it to the result
    while (carry > 0) 
	{
        result.addDigit(carry % 10); // Add the last digit of carry to the result using the public method
        carry /= 10; // Update carry (remove the digit that was just stored)
    }

    // Reverse the result digits to correct the order
    result.reverseDigits();
    return result; // Return the final product as a new BigInt2 object
}


int main() {
    BigInt2 num1(123);
    BigInt2 num2(456);
    
    // Print the numbers
    cout << "Num1: ";
    num1.print(cout);
    cout << endl;

    cout << "Num2: ";
    num2.print(cout);
    cout << endl;

    // Addition of two BigInt2 objects
    BigInt2 sum = num1 + num2;
    cout << "Sum: ";
    sum.print(cout);
    cout << endl;

    // Addition of BigInt2 and an integer
    BigInt2 sum2 = num1 + 789;
    cout << "Sum with integer: ";
    sum2.print(cout);
    cout << endl;

    // Post-increment
    num1++;
    cout << "Num1 after increment: ";
    num1.print(cout);
    cout << endl;

    // Multiplication of BigInt2 with an integer
    BigInt2 product = multiply(num1, 10);
    cout << "Product: ";
    product.print(cout);
    cout << endl;

    return 0;
}

