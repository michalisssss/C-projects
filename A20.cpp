#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>    // Για την συνάρτηση rand
#include <ctime>      // Για την αρχικοποίηση της rand()
#include <algorithm>

using namespace std;

class Maze {
private:
    vector<string> map; // Ο χάρτης του λαβυρίνθου

public:
    // Κατασκευαστής που διαβάζει τον χάρτη από αρχείο
    Maze(const string &filename) {
        ifstream infile(filename);
        if (!infile) {
            throw "Error opening file!"; // Ρίψη εξαίρεσης εάν δεν μπορεί να ανοίξει το αρχείο
        }
        
        string line;
        while (getline(infile, line)) 
		{
            map.push_back(line); // Προσθήκη κάθε γραμμής στο vector map
        }
        infile.close();
    }

    // Μέθοδος που τυπώνει τον χάρτη
    void printMap(ostream &os) const 
	{
        for (auto it = map.begin(); it != map.end(); it++) 
		{
            os << *it << endl;
        }
    }

    // Μέθοδος που τροποποιεί μια συγκεκριμένη θέση στον χάρτη
    void modifyPosition(int x, int y, char newChar)
	{
        if (x < 0 || x >= map.size() || y < 0 || y >= map[0].size()) 
		{
            throw "Position out of bounds!"; // Ρίψη εξαίρεσης για μη έγκυρη θέση
        }
        map[x][y] = newChar;
    }

    // Μέθοδος που αποθηκεύει τον χάρτη σε αρχείο κειμένου
    void saveToFile(const string &filename) const 
	{
        ofstream outfile(filename.c_str());
        if (!outfile) 
		{
            throw "Error writing to file!"; // Ρίψη εξαίρεσης εάν δεν μπορεί να ανοίξει το αρχείο για εγγραφή
        }
        
        for (auto it = map.begin(); it != map.end(); it++) 
		{
            outfile << *it << endl;
        }
        outfile.close();
    }

    // Μέθοδος που βρίσκει τυχαία θέση που είναι διάδρομος
    pair<int, int> findRandomCorridor() const 
	{
        srand(time(0)); // Αρχικοποίηση του random seed
        vector<pair<int, int>> corridors;

        for (int i = 0; i < map.size(); ++i) 
		{
            for (int j = 0; j < map[i].size(); ++j) 
			{
                if (map[i][j] == ' ') 
				{
                    corridors.push_back({i, j}); // Προσθήκη θέσης στον vector αν είναι διάδρομος
                }
            }
        }

        if (corridors.empty()) 
		{
            throw "No corridors found in the maze!"; // Ρίψη εξαίρεσης αν δεν υπάρχουν διάδρομοι
        }

        int randomIndex = rand() % corridors.size();
        return corridors[randomIndex]; // Επιστροφή τυχαίας θέσης
    }

    // Μέθοδος που δημιουργεί κατακόρυφα συμμετρικό χάρτη
    Maze createSymmetricMap() const 
	{
        Maze symmetricMap = *this; // Δημιουργία αντιγράφου του τρέχοντος χάρτη

        for (int i = 0; i < symmetricMap.map.size(); ++i) 
		{
            reverse(symmetricMap.map[i].begin(), symmetricMap.map[i].end()); // Αναστροφή κάθε γραμμής
        }

        return symmetricMap;
    }
};

int main() {
    try {
        // Δημιουργία λαβυρίνθου από το αρχείο "maze.txt"
        Maze maze("maze.txt");

        // Εκτύπωση του αρχικού χάρτη
        cout << "Original Maze:" << endl;
        maze.printMap(cout);

        // Τροποποίηση μιας θέσης στον χάρτη
        maze.modifyPosition(2, 3, '*');
        cout << "\nMaze after modification:" << endl;
        maze.printMap(cout);

        // Αποθήκευση του χάρτη σε νέο αρχείο
        maze.saveToFile("modified_maze.txt");

        // Εύρεση τυχαίας θέσης διαδρόμου
        pair<int, int> corridor = maze.findRandomCorridor();
        cout << "\nRandom corridor found at position: (" << corridor.first << ", " << corridor.second << ")" << endl;

        // Δημιουργία κατακόρυφα συμμετρικού χάρτη και εκτύπωση του
        Maze symmetricMaze = maze.createSymmetricMap();
        cout << "\nSymmetric Maze:" << endl;
        symmetricMaze.printMap(cout);
    }
    catch (const char* e) {
        cout << "Error: " << e << endl; // Εκτύπωση μηνύματος λάθους
    }

    return 0;
}

