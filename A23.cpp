#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cstring>

using namespace std;

class BigInt {
private:
    vector<int> digits; // Αποθήκευση των ψηφίων του αριθμού

public:
    // Κατασκευαστές
    BigInt();  // Default constructor για 0
    BigInt(int num);  // Από ακέραιο αριθμό
    BigInt(const string &numStr);  // Από C++ string
    BigInt(const BigInt &other);  // Αντιγραφή από άλλο BigInt

    // Υπερφόρτωση τελεστών
    BigInt operator+(const BigInt &right) const;  // Πρόσθεση
    BigInt operator++(int);  // Μετααύξηση (postfix)
    bool operator>(const BigInt &right) const;  // Σύγκριση

    // Επιστροφή ως C-string
    const char* getC_str() const;

    // Δημόσια μέθοδος για εκτύπωση του αριθμού
    void print(ostream &out) const;
};

// Default constructor για 0
BigInt::BigInt() {
    digits.push_back(0);
}

// Από ακέραιο αριθμό
BigInt::BigInt(int num) {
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

// Από C++ string
BigInt::BigInt(const string &numStr) 
{
	int num = stoi(numStr);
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

// Αντιγραφή από άλλο BigInt
BigInt::BigInt(const BigInt &other) 
{
    digits = other.digits;
}

// Απλοποιημένη υπερφόρτωση τελεστή πρόσθεσης
BigInt BigInt::operator+(const BigInt &right) const {
    BigInt result; // Το αποτέλεσμα της πρόσθεσης
    result.digits.clear(); // Καθαρισμός των ψηφίων του αποτελέσματος
    
    int carry = 0; // Κρατούμενο για την πρόσθεση
    int i = digits.size() - 1; // Δείκτης για τα ψηφία του αριστερού αριθμού
    int j = right.digits.size() - 1; // Δείκτης για τα ψηφία του δεξιού αριθμού

    // Πρόσθεση ψηφίων από τα δύο BigInt
    while (i >= 0 || j >= 0 || carry > 0) {
        int digit1 = (i >= 0) ? digits[i] : 0; // Ψηφίο από τον αριστερό αριθμό ή 0 αν εξαντληθούν τα ψηφία
        int digit2 = (j >= 0) ? right.digits[j] : 0; // Ψηφίο από τον δεξιό αριθμό ή 0 αν εξαντληθούν τα ψηφία
        
        int sum = digit1 + digit2 + carry; // Πρόσθεση ψηφίων και του κρατούμενου
        carry = sum / 10; // Υπολογισμός νέου κρατούμενου
        result.digits.push_back(sum % 10); // Προσθήκη του τελευταίου ψηφίου του αθροίσματος στο αποτέλεσμα
        
        i--; // Προχωράμε στο επόμενο ψηφίο του αριστερού αριθμού
        j--; // Προχωράμε στο επόμενο ψηφίο του δεξιού αριθμού
    }

    // Αντιστρέφουμε τα ψηφία του αποτελέσματος για να είναι στη σωστή σειρά
    reverse(result.digits.begin(), result.digits.end());
    return result; // Επιστροφή του αποτελέσματος
}

// Υπερφόρτωση τελεστή ++ (postfix)
BigInt BigInt::operator++(int) 
{
    BigInt result = *this; // Αποθήκευση της τρέχουσας κατάστασης
    *this = *this + BigInt(1); // Αυξάνουμε τον αριθμό κατά 1
    return result; // Επιστροφή της παλιάς κατάστασης
}


// Υπερφόρτωση τελεστή >
bool BigInt::operator>(const BigInt &right) const 
{
    if (digits.size() > right.digits.size()) return true;
    if (digits.size() < right.digits.size()) return false;

    for (int i = 0; i < digits.size(); ++i) {
        if (digits[i] > right.digits[i]) return true;
        if (digits[i] < right.digits[i]) return false;
    }

    return false;
}

const char* BigInt::getC_str() const {
    // Δημιουργία του buffer για το C-string
    char* cstr = new char[digits.size() + 1]; // +1 για τον null terminator

    // Μετατροπή των ψηφίων σε C-string
    for (int i = 0; i < digits.size(); ++i) 
	{
        cstr[i] = digits[i] + '0';
    }
    cstr[digits.size()] = '\0'; // Null terminator

    return cstr;
}


// Δημόσια μέθοδος για εκτύπωση του αριθμού
void BigInt::print(ostream &out) const 
{
    for (int i = 0; i < digits.size(); ++i) 
	{
        out << digits[i];
    }
}

// Υπερφόρτωση τελεστή <<
ostream& operator<<(ostream &out, const BigInt &num)
 {
    num.print(out);
    return out;
}

// Κύρια συνάρτηση για δοκιμή
int main() {
    BigInt num1(12345);
    BigInt num2("67890");
    BigInt num3 = num1 + num2;

    cout << "Num1: " << num1 << endl;
    num1++;
    cout << "Num1++: " << num1 << endl;
    cout << "Num2: " << num2 << endl;
    cout << "Num1 + Num2: " << num3 << endl;

    cout << "Is Num1 > Num2? " << (num1 > num2 ? "Yes" : "No") << endl;

    cout << "Num1 as C-string: " << num1.getC_str() << endl;

    num1++;
    cout << "Num1 after increment: " << num1 << endl;

    return 0;
}

