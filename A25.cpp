#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class FileOP {
private:
    string filename;

public:
    // Κατασκευαστής
    FileOP(const string &file) : filename(file) {}

    // Υπολογισμός μεγέθους αρχείου
    long long getSize() const {
        ifstream file(filename, ios::ate);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file for size calculation." << endl;
            return -1; // Επιστρέφουμε -1 για να δείξουμε ότι δεν ήταν δυνατή η ανάγνωση του μεγέθους
        }
        int size = file.tellg();
        file.close();
        return size;
    }

    // Αντιγραφή αρχείου
    void copy(const string &dst) const {
        ifstream src(filename);
        if (!src.is_open()) {
            cerr << "Error: Unable to open source file for copying." << endl;
            return;
        }
        ofstream dest(dst, ios::binary);
        if (!dest.is_open()) {
            cerr << "Error: Unable to open destination file for copying." << endl;
            return;
        }
        dest << src.rdbuf();
    }

    // Αποθήκευση vector<string> στο αρχείο
    void vectorToFile(const vector<string> &v) const {
        ofstream file(filename, ios::trunc); // Ανοίγει το αρχείο και διαγράφει το περιεχόμενο
        if (!file.is_open()) {
            cerr << "Error: Unable to open file for writing." << endl;
            return;
        }
        for (int i = 0; i < v.size(); ++i) {
            file << v[i] << endl;
        }
    }

    // Ανάγνωση περιεχομένου αρχείου και επιστροφή vector<string>
    vector<string> vectorFromFile() const {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file for reading." << endl;
            return vector<string>(); // Επιστρέφουμε ένα κενό vector σε περίπτωση σφάλματος
        }
        vector<string> content;
        string line;
        while (getline(file, line)) {
            content.push_back(line);
        }
        return content;
    }
};

// Συνάρτηση κύριας εκτέλεσης
int main() {
    try {
        // Δημιουργία του FileOP
        FileOP fileOp("example.txt");

        // Δημιουργία vector<string> για αποθήκευση στο αρχείο
        vector<string> data;
        data.push_back("Line 1");
        data.push_back("Line 2");
        data.push_back("Line 3");
        fileOp.vectorToFile(data);

        // Ανάγνωση του αρχείου και εμφάνιση περιεχομένου
        vector<string> content = fileOp.vectorFromFile();
        cout << "File content after saving vector:" << endl;
        for (int i = 0; i < content.size(); ++i) {
            cout << content[i] << endl;
        }

        // Υπολογισμός μεγέθους αρχείου
        long long int = fileOp.getSize();
        if (size >= 0) {
            cout << "File size: " << size << " bytes" << endl;
        }

        // Αντιγραφή αρχείου
        fileOp.copy("example_copy.txt");
        cout << "File copied to example_copy.txt" << endl;

    } catch (const char* e) {
        cerr << "Exception: " << e << endl;
    }

    return 0;
}

