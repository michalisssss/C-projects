#include <iostream>
#include <sstream> // Για stringstream

using namespace std;

class BigReal {
    private:
        string num;
    public:
        BigReal();
        BigReal(const BigReal &ob);
        BigReal(const string &num); // Σωστός τύπος παραμέτρου
        ~BigReal();
        BigReal operator+(const BigReal &right) const; // Σημαντικό να είναι const
        bool operator==(const BigReal &right) const;
        string getNum() const;
};

// Ορισμός των μεθόδων

// Κατασκευαστής με παράμετρο string
BigReal::BigReal(const string &num)
{
	this->num = num;
}

// Αντιγραφέας κατασκευαστής
BigReal::BigReal(const BigReal &ob)
{
	this->num = ob.num;
}

// Default κατασκευαστής
BigReal::BigReal()
{
	this->num = "0.0";
}

// Καταστροφέας
BigReal::~BigReal()
{
	
}

// Υπερφόρτωση του τελεστή "+"
BigReal BigReal::operator+(const BigReal &right) const 
{
    // Μετατροπή της συμβολοσειράς σε double
    stringstream ss1(this->num);
    double leftNum;
    ss1 >> leftNum;

    stringstream ss2(right.num);
    double rightNum;
    ss2 >> rightNum;

    // Υπολογισμός του αθροίσματος
    double sum = leftNum + rightNum;

    // Μετατροπή του αποτελέσματος σε string
    stringstream ss3;
    ss3 << sum;

    return BigReal(ss3.str()); // Επιστροφή νέου BigReal με την τιμή του αθροίσματος
}

// Υπερφόρτωση του τελεστή "=="
bool BigReal::operator==(const BigReal &right) const 
{
    return this->num == right.num;
}

// Μέθοδος για επιστροφή του αριθμού ως string
string BigReal::getNum() const 
{
    return num;
}

// Υπερφόρτωση του τελεστή "<<"
ostream &operator<<(ostream &left, const BigReal &right) 
{
    left << right.getNum();
    return left;
}

// Κύρια συνάρτηση για έλεγχο
int main() {
    BigReal num1("123.456");
    BigReal num2("654.321");

    BigReal sum = num1 + num2;
    cout << "Sum: " << sum << endl;

    if (num1 == num2) {
        cout << "The numbers are equal." << endl;
    } else {
        cout << "The numbers are not equal." << endl;
    }

    return 0;    
}

