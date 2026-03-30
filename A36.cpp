#include <iostream>
#include <list>
#include <string>
#include <set>

using namespace std;

// Βασική κλάση για τα οχήματα
class Vehicle {
protected:
    string brand;
    double price;
public:
    Vehicle(string brand, double price) : brand(brand), price(price) {}
    virtual ~Vehicle() {}

    virtual void printAll() const = 0;

    double getPrice() const {
        return price;
    }

    string getBrand() const {
        return brand;
    }
};

// Υποκλάση για κανονικά ποδήλατα
class Bike : public Vehicle {
public:
    Bike(string brand, double price) : Vehicle(brand, price) {}
    ~Bike() {}

    void printAll() const {
        cout << "Brand: " << brand << ", Price: " << price << " (Non-Electric Bike)" << endl;
    }
};

// Κλάση για ηλεκτρικά ποδήλατα
class ElectricBike : public Vehicle {
private:
    int batteryLife;
public:
    ElectricBike(string brand, double price, int batteryLife) 
        : Vehicle(brand, price), batteryLife(batteryLife) {}
    ~ElectricBike() {}

    void printAll() const {
        cout << "Brand: " << brand << ", Price: " << price << ", Battery Life: " << batteryLife << " hours (Electric Bike)" << endl;
    }
};

// Δημιουργία λίστας με συνδυασμένα αντικείμενα
list<Vehicle*> combinedList() {
    list<Vehicle*> vehicles;

    vehicles.push_back(new Bike("Trek", 500));                // Κανονικό ποδήλατο
    vehicles.push_back(new ElectricBike("Specialized", 1500, 5));  // Ηλεκτρικό ποδήλατο
    vehicles.push_back(new Bike("Giant", 700));               // Κανονικό ποδήλατο
    vehicles.push_back(new ElectricBike("Giant", 2000, 6));        // Ηλεκτρικό ποδήλατο

    return vehicles;
}

// Συνάρτηση για υπολογισμό του μέσου όρου τιμής των ηλεκτρικών ποδηλάτων
double calculateAverageElectricBikePrice(const list<Vehicle*>& vehicles) {
    double totalPrice = 0.0;
    int count = 0;

    for (list<Vehicle*>::const_iterator it = vehicles.begin(); it != vehicles.end(); ++it) {
        ElectricBike* ebike = dynamic_cast<ElectricBike*>(*it);
        if (ebike) {
            totalPrice += ebike->getPrice();
            count++;
        }
    }

    return count ? totalPrice / count : 0.0;
}

// Υπερφόρτωση του τελεστή << για εκτύπωση μοναδικών μαρκών οχημάτων
ostream& operator<<(ostream& os, const list<Vehicle*>& vehicles) {
    set<string> uniqueBrands;

    for (auto it = vehicles.begin(); it != vehicles.end(); ++it) 
	{
        uniqueBrands.insert((*it)->getBrand());
    }

    for (auto it = uniqueBrands.begin(); it != uniqueBrands.end(); ++it) {
        os << *it << endl;
    }

    return os;
}

// Συνάρτηση main για επίδειξη
int main() {
    list<Vehicle*> vehicles = combinedList();

    cout << "Vehicle Attributes:" << endl;
    for (list<Vehicle*>::const_iterator it = vehicles.begin(); it != vehicles.end(); ++it) {
        (*it)->printAll();
    }

    double averagePrice = calculateAverageElectricBikePrice(vehicles);
    cout << "Average price of electric bikes: " << averagePrice << endl;

    cout << "Unique Vehicle Brands in Store:" << endl;
    cout << vehicles;

    for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
        delete *it;
    }

    return 0;
}

