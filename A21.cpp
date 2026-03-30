#include <iostream>
#include <fstream>

using namespace std;

template <typename T>
class Darray {
private:
    T* arr;
    int size;

public:
    // Constructor που διαβάζει το περιεχόμενο από το αρχείο και υπολογίζει το μέγεθος αυτόματα
    Darray(const string &filename);

    // Destructor για αποδέσμευση μνήμης
    ~Darray();

    // Μέθοδος για αποθήκευση του πίνακα σε binary αρχείο
    void toBin(const string &filename) const;

    // Μέθοδος για επιστροφή του μεγέθους του πίνακα
    int getSize() const;
};

template <typename T>
Darray<T>::Darray(const string &filename) 
{
    ifstream reader(filename.c_str(), ios::in | ios::binary | ios::ate);
    if (!reader.is_open()) 
	{
        throw "Error opening file for reading";
    }

    size = reader.tellg() / sizeof(T); // Υπολογισμός του μεγέθους του πίνακα
    reader.seekg(0, ios::beg); // Επαναφορά της θέσης ανάγνωσης στην αρχή

    arr = new T[size];
    reader.read(reinterpret_cast<char*>(arr), size * sizeof(T));

    if (!reader) 
	{
        delete[] arr;
        throw "Error reading data from file";
    }

    reader.close();
}

template <typename T>
Darray<T>::~Darray() 
{
    delete[] arr;
}

template <typename T>
void Darray<T>::toBin(const string &filename) const {
    ofstream writer(filename.c_str(), ios::out | ios::binary);
    if (!writer.is_open()) {
        throw "Error opening file for writing";
    }

    writer.write(reinterpret_cast<const char*>(arr), size * sizeof(T));

    if (!writer) 
	{
        throw "Error writing data to file";
    }

    writer.close();
}

template <typename T>
int Darray<T>::getSize() const 
{
    return size;
}

int main() {
    try {
        Darray<int> myArray("input.bin");

        cout << "Size of the array: " << myArray.getSize() << endl;

        myArray.toBin("output.bin");
    } catch (const char* msg) {
        cerr << msg << endl;
    }

    return 0;
}

