#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class TextFileManager {
private:
    vector<string> lines;

public:
    // Κατασκευαστής που διαβάζει το αρχείο και αποθηκεύει τις γραμμές στη μνήμη
    TextFileManager(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error opening file: " << filename << endl;
            exit(1);
        }
        string line;
        while (getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
    }

    // Διαγραφή γραμμής
    void deleteLine(int lineNumber) {
        if (lineNumber < 1 || lineNumber > lines.size()) {
            cerr << "Line number out of range." << endl;
            return;
        }
        lines.erase(lines.begin() + lineNumber - 1);
    }

    // Αντιγραφή γραμμής
    void copyLine(int fromLine, int toLine) {
        if (fromLine < 1 || fromLine > lines.size() || toLine < 1 || toLine > lines.size()) {
            cerr << "Line number out of range." << endl;
            return;
        }
        lines.insert(lines.begin() + toLine - 1, lines[fromLine - 1]);
    }

    // Εγγραφή του περιεχομένου σε κανάλι εξόδου
    void writeToStream(ostream& os) const {
        for (int i = 0; i < lines.size(); ++i) {
            os << lines[i] << endl;
        }
    }
};

int main() {
    // Δημιουργία του αντικειμένου με βάση το όνομα αρχείου
    TextFileManager tfm("example.txt");

    // Διαγραφή της δεύτερης γραμμής
    tfm.deleteLine(2);

    // Αντιγραφή της πρώτης γραμμής πριν από την τρίτη γραμμή
    tfm.copyLine(1, 3);

    // Εγγραφή του περιεχομένου στο std::cout (στην κονσόλα)
    cout << "Modified file content:" << endl;
    tfm.writeToStream(cout);

    return 0;
}



































