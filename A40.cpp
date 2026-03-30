#include <iostream>
#include <vector>

using namespace std;

// Βασική Κλάση Shape για να ενσωματώσουμε πολυμορφισμό
class Shape {
public:
	
    virtual double emb() const;
    virtual ~Shape();
};

double Shape::emb() const
{
	
}

Shape::~Shape()
{
	
}

// Κλάση Square που κληρονομεί από την Shape
class Square : public Shape {
private:
    double side;

public:
    // Κατασκευαστής
    Square(double s);

    // Υλοποίηση της μεθόδου emb για το Square
    double emb() const;

    // Getter για την πλευρά
    double getSide() const;
};

// Κλάση Rectangle που κληρονομεί από την Shape
class Rectangle : public Shape {
private:
    double length;
    double width;

public:
    // Κατασκευαστής
    Rectangle(double l, double w);

    // Υλοποίηση της μεθόδου emb για το Rectangle
    double emb() const;

    // Getters για το μήκος και το πλάτος
    double getLength() const;
    double getWidth() const;
};

// Υλοποίηση Μεθόδων της Κλάσης Square
Square::Square(double s)
{
	side = s;
}

double Square::emb() const
{
    return side * side;
}

double Square::getSide() const {
    return side;
}

// Υλοποίηση Μεθόδων της Κλάσης Rectangle
Rectangle::Rectangle(double l, double w)
{
	length = l;
	width = w;
}

double Rectangle::emb() const
{
    return length * width;
}

double Rectangle::getLength() const 
{
    return length;
}

double Rectangle::getWidth() const 
{
    return width;
}

// Συνάρτηση που δέχεται vector με δείκτες σε Shape και εκτυπώνει τα ορθογώνια παραλληλόγραμμα
void printRectangles(const vector<Shape*> &shapes, ostream& os) 
{
    for (int i = 0; i < shapes.size(); ++i) 
	{
        Rectangle* rect = dynamic_cast<Rectangle*>(shapes[i]);
        if (rect) 
            os << "Length: " << rect->getLength() << ", Width: " << rect->getWidth() << ", Area: " << rect->emb() << endl;
        
        //ENALLAKTIKOS TROPOS POU PROSWPIKA PROTIMW EINAI TOY 43 
		// XRHSIMOPOIEI FOR LOOP ME ITERATOR
		//EPISHS DEN APAITEI getters kai exei apla ftiaksei print function
    }
}

int main() {

    // Δημιουργία vector με δείκτες σε αντικείμενα Shape
    vector<Shape*> shapes;
    shapes.push_back(new Square(5.0));
    shapes.push_back(new Square(3.0));
    shapes.push_back(new Rectangle(4.0, 6.0));
    shapes.push_back(new Rectangle(7.0, 2.0));

    // Εκτύπωση μόνο των ορθογώνιων παραλληλογράμμων
    printRectangles(shapes, cout);

	for(int i = 0; i < shapes.size(); i++)
	{
		delete shapes[i];
	}
	
    return 0;
}

