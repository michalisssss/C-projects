#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

class FileHandler {
private:
    string filename;

public:
    // Κατασκευαστής
    FileHandler(const string& fname)
    {
    	filename = fname;
	}

    // Επιστρέφει το μέγεθος του αρχείου σε bytes
    long getSize() const {
        fstream reader(filename, ios::in | ios::binary | ios::ate);  // Χρήση ios::binary για ακριβές μέγεθος
        if (!reader.is_open()) {
            cerr << "Σφάλμα κατά το άνοιγμα του αρχείου!" << endl;
            return -1;
        }

        long size = reader.tellg();  // Λαμβάνει το μέγεθος του αρχείου
        reader.close();
        return size;
    }

    // Αντιγράφει το αρχείο σε ένα άλλο
    void copyFile(const string& destFilename) const {
        ifstream src(filename, ios::binary);
        ofstream dest(destFilename, ios::binary);

        if (!src.is_open() || !dest.is_open()) {
            cerr << "Σφάλμα κατά το άνοιγμα των αρχείων!" << endl;
            return;
        }

        dest << src.rdbuf();  // Αντιγράφει τα περιεχόμενα
        cout << "Το αρχείο αντιγράφηκε με επιτυχία στο " << destFilename << endl;

        src.close();
        dest.close();
    }

    // Δημιουργεί ένα νέο αρχείο με τα δεδομένα του αρχικού σε ανάποδη σειρά
    void reverseFile(const string& dstfilename) const {
        ifstream src(filename, ios::binary | ios::ate);
        ofstream dest(dstfilename, ios::binary);

        if (!src.is_open() || !dest.is_open()) {
            cerr << "Σφάλμα κατά το άνοιγμα των αρχείων!" << endl;
            return;
        }

        long fileSize = src.tellg();
        char byte;

        // Ανάγνωση και εγγραφή σε ανάποδη σειρά
        for (long i = fileSize - 1; i >= 0; --i) {
            src.seekg(i);
            src.read(&byte, 1);
            dest.write(&byte, 1);
        }

        cout << "Το αρχείο δημιουργήθηκε με ανάποδη σειρά στο " << dstfilename << endl;

        src.close();
        dest.close();
    }
};

// Παράδειγμα main για την επίδειξη των λειτουργιών
int main() {
    system("chcp 1253");
    // Δημιουργία αντικειμένου FileHandler
    FileHandler fileHandler("example.txt");

    // 1. Εμφάνιση μεγέθους αρχείου
    long size = fileHandler.getSize();
    if (size != -1) {
        cout << "Μέγεθος αρχείου: " << size << " bytes" << endl;
    }

    // 2. Αντιγραφή αρχείου
    string copyFilename = "copy_of_example.txt";
    fileHandler.copyFile(copyFilename);

    // 3. Δημιουργία ανάποδου αρχείου
    string reversedFilename = "reversed_example.txt";
    fileHandler.reverseFile(reversedFilename);

    return 0;
}

