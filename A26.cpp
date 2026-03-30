#include <iostream>
#include <fstream>
#include <sstream>
#include <list>
#include <algorithm>
#include <cstring>

using namespace std;

class Product {
    private:
        char* code;
        string desc;
        float price;
    public:
        Product(char*, string, float);
        ~Product();
        char* getCode() const;
        string getDesc() const;
        float getPrice() const;
};

Product::Product(char* in_code, string in_desc, float in_price)
{
    code = new char [strlen(in_code) + 1];
    strcpy(code, in_code);
    desc = in_desc;
    price = in_price;
}

Product::~Product()
{
    delete [] code;
}

char* Product::getCode() const
{
    return code;
}

string Product::getDesc() const
{
    return desc;
}

float Product::getPrice() const
{
    return price;
}

// Συνάρτηση για την ανάγνωση προϊόντων από αρχείο
list<Product> readProductsFromFile(const string& filename) {
    list<Product> products;
    ifstream file(filename.c_str());
    string line;

    if (!file.is_open()) {
        cerr << "Could not open the file!" << endl;
        return products;
    }

    while (getline(file, line)) {
        istringstream iss(line);
        string codeStr, description, priceStr;
        float price;
        
        getline(iss, codeStr, ';');
        getline(iss, description, ';');
        getline(iss, priceStr, ';');
        price = stof(priceStr);

        char* code = new char[codeStr.size() + 1];
        strcpy(code, codeStr.c_str());

        products.push_back(Product(code, description, price));
        
        delete [] code;
    }
    file.close();
    return products;
}

// Συνάρτηση για τη διαγραφή προϊόντων με συγκεκριμένη τιμή
void removeProductsByPrice(list<Product>& products, float targetPrice) 
{
    for (auto it = products.begin(); it != products.end(); ) {
        if (it->getPrice() == targetPrice) 
		{
            it = products.erase(it); // Ενημερώνουμε τον iterator με τον νέο που επιστρέφει το erase
        } 
		else 
		{
            ++it;
        }
    }
}

// Επίδειξη λειτουργίας
int main() {
    // Ανάγνωση προϊόντων από αρχείο
    list<Product> products = readProductsFromFile("products.txt");

    // Εκτύπωση όλων των προϊόντων
    cout << "Products before removal:" << endl;
    for (const auto& product : products) {
        cout << "Code: " << product.getCode() 
             << ", Description: " << product.getDesc() 
             << ", Price: " << product.getPrice() << endl;
    }

    // Διαγραφή προϊόντων με τιμή 15.0
    removeProductsByPrice(products, 15.0f);

    // Εκτύπωση των προϊόντων μετά τη διαγραφή
    cout << "\nProducts after removal of those with price 15.0:" << endl;
    for (const auto& product : products) {
        cout << "Code: " << product.getCode() 
             << ", Description: " << product.getDesc() 
             << ", Price: " << product.getPrice() << endl;
    }

    return 0;
}

