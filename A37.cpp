#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class FileOP {
public:
    void copy(const string& source, const string& destination);
    void toBinFile(const vector<int>& arr, const string& filename);
    void fromDoubleFile(const string& filename, vector<double>& numbers);
};

// Λειτουργία αντιγραφής αρχείου
void FileOP::copy(const string& source, const string& destination) {
    // Έλεγχος αν το αρχείο προορισμού υπάρχει ήδη
    ifstream checkFile(destination);
    if (checkFile.is_open()) 
	{
        checkFile.close();
        throw "Error: File already exists.";
    }

    // ’νοιγμα αρχείου πηγής
    fstream reader(source.c_str(), ios::in);
    if (!reader.is_open()) 
	{
        throw "Error: Source file could not be opened.";
    }

    // ’νοιγμα αρχείου προορισμού
    fstream writer(destination.c_str(), ios::out);
    if (!writer.is_open()) 
	{
        throw "Error: Destination file could not be created.";
    }

    // Αντιγραφή του περιεχομένου γραμμή προς γραμμή
    writer << reader.rdbuf();
	/*
	string line;
    while (getline(reader, line)) {
        writer << line << endl;
    }
	*/
	
    reader.close();
    writer.close();
}

// Λειτουργία αποθήκευσης πίνακα ακεραίων σε binary αρχείο
void FileOP::toBinFile(const vector<int>& arr, const string& binfile) {
    ofstream writer(binfile.c_str(), ios::out | ios::binary);

    if (!writer.is_open()) 
	{
        throw "Error: File could not be opened for writing.";
    }

    // Αποθήκευση του πίνακα ακεραίων σε binary μορφή
    writer.write(reinterpret_cast<const char*>(&arr[0]), arr.size() * sizeof(int));
    writer.close();
}

// Λειτουργία διαβάσματος αρχείου πραγματικών αριθμών
void FileOP::fromDoubleFile(const string& filename, vector<double>& numbers) 
{
    ifstream reader(filename);

    if (!reader.is_open()) 
	{
        throw "Error: File could not be opened for reading.";
    }

    string line;
    double value;
    while (getline(reader, line)) 
	{
        value = stod(line);  // Μετατροπή της συμβολοσειράς σε double
        numbers.push_back(value);
    }

    reader.close();
}

// Main function to demonstrate functionality
int main() 
{
    try {
        FileOP op;

        // Επίδειξη αντιγραφής αρχείου
        op.copy("file1.txt", "file2.txt");
        cout << "File copied successfully." << endl;

        // Δημιουργία πίνακα ακεραίων και εγγραφή σε binary αρχείο
        vector<int> arr = {10, 20, 30};
        op.toBinFile(arr, "binfile.dat");
        cout << "Array saved to binary file successfully." << endl;

        // Διάβασμα πραγματικών αριθμών από text αρχείο
        vector<double> realNumbers;
        op.fromDoubleFile("doublefile.txt", realNumbers);
        cout << "Double file read successfully. Numbers are:" << endl;
        for (double num : realNumbers) {
            cout << num << " ";
        }
        cout << endl;

    } catch (const char* e) {
        cerr << e << endl;
    }

    return 0;
}

