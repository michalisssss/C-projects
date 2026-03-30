#include <iostream>
#include <vector>
#include <algorithm> // Για την συνάρτηση sort

using namespace std;

class Rectangle {
    private:
        int *length;
        int *width;
    public:
        Rectangle(int length, int width);
        Rectangle(const Rectangle &other); // Αντιγραφέας κατασκευαστής
        Rectangle& operator=(const Rectangle &other); // Αντιγραφή ανάθεσης
        ~Rectangle(); // Καταστροφέας

        int area() const; // Επιστρέφει το εμβαδόν του παραλληλόγραμμου
        bool operator<(const Rectangle &other) const; // Σύγκριση για ταξινόμηση

        // Για εμφάνιση του Rectangle (προαιρετικά)
        void display() const;
};

// Κατασκευαστής με παράμετρο
Rectangle::Rectangle(int length, int width) {
    this->length = new int(length);
    this->width = new int(width);
}

// Αντιγραφέας κατασκευαστής
Rectangle::Rectangle(const Rectangle &other) {
    this->length = new int(*other.length);
    this->width = new int(*other.width);
}

// Αντιγραφή ανάθεσης
Rectangle& Rectangle::operator=(const Rectangle &other) {
    if (this != &other) 
	{ 	// Αυτοανάθεση
        delete length;
        delete width;
        this->length = new int(*other.length);
        this->width = new int(*other.width);
    }
    return *this;
}

// Καταστροφέας
Rectangle::~Rectangle() {
    delete length;
    delete width;
}

// Επιστρέφει το εμβαδόν του παραλληλόγραμμου
int Rectangle::area() const {
    return (*length) * (*width);
}

// Υλοποίηση τελεστή σύγκρισης για ταξινόμηση
bool Rectangle::operator<(const Rectangle &other) const 
{
    return this->area() < other.area();
}

// Μέθοδος για εμφάνιση του Rectangle
void Rectangle::display() const {
    cout << "Length: " << *length << ", Width: " << *width << ", Area: " << area() << endl;
}

// Template συνάρτηση για ταξινόμηση πίνακα
template <typename T>
void Tsort(vector<T> &vec) 
{
    sort(vec.begin(), vec.end());
}

int main() {
    vector<Rectangle> rectangles;

    // Δημιουργία και προσθήκη ορθογωνίων παραλληλόγραμμων
    Rectangle rect1(10, 5);
    Rectangle rect2(8, 6);
    Rectangle rect3(7, 7);
    Rectangle rect4(12, 4);

    rectangles.push_back(rect1);
    rectangles.push_back(rect2);
    rectangles.push_back(rect3);
    rectangles.push_back(rect4);

    // Εμφάνιση πριν την ταξινόμηση
    cout << "Before sorting:" << endl;
    for (int i = 0; i < rectangles.size(); ++i) {
        rectangles[i].display();
    }

    // Ταξινόμηση του πίνακα
    Tsort(rectangles);

    // Εμφάνιση μετά την ταξινόμηση
    cout << "\nAfter sorting:" << endl;
    for (int i = 0; i < rectangles.size(); ++i) 
	{
        rectangles[i].display();
    }

    return 0;
}

