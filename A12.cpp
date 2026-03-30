#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class Cell {
private:
    string cell_type;
    string value;

public:
    Cell(string type, string val) : cell_type(type), value(val) {}

    string getType() const {
        return cell_type;
    }

    string getValue() const {
        return value;
    }

    void setValue(string val) {
        value = val;
    }
};

class Spreadsheet {
private:
    int rows;
    int cols;
    vector<vector<Cell*>> sheet;

public:
    // Constructor that initializes the sheet with specified rows and columns
    Spreadsheet(int r, int c)
	{
		rows = min(r, 10000);
		cols = min(c, 200);
		sheet.resize(rows, vector<Cell*>(cols));
    }

    // Destructor to clean up dynamically allocated memory
    ~Spreadsheet() 
	{
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                delete sheet[i][j];
            }
        }
    }

    // Insert a cell at a specific position
    void insertCell(int row, int col, string type, string value) {
        if (row >= 0 && row < rows && col >= 0 && col < cols) {
            delete sheet[row][col]; // Free existing cell if it exists
            sheet[row][col] = new Cell(type, value);
        } else {
            cerr << "Invalid cell position!" << endl;
        }
    }

    // Get a cell at a specific position
    Cell* getCell(int row, int col) const 
	{
        if (row >= 0 && row < rows && col >= 0 && col < cols) 
		{
            return sheet[row][col];
        } 
		else 
		{
            cerr << "Invalid cell position!" << endl;
            return nullptr;
        }
    }

    // Delete a cell at a specific position
    void deleteCell(int row, int col) {
        if (row >= 0 && row < rows && col >= 0 && col < cols) 
		{
            delete sheet[row][col];
            sheet[row][col] = nullptr;
        } else {
            cerr << "Invalid cell position!" << endl;
        }
    }

    // Save the spreadsheet to a CSV file
    void saveToCSV(const string &filename) const 
	{
        ofstream file(filename);

        if (!file.is_open()) 
		{
            cerr << "Could not open the file!" << endl;
            return;
        }

        int maxRow = 0, maxCol = 0;

        // Determine the boundaries of the data in the sheet
        for (int i = 0; i < rows; ++i) 
		{
            for (int j = 0; j < cols; ++j) 
			{
                if (sheet[i][j] != nullptr) 
				{
                    if (i > maxRow) maxRow = i;
                    if (j > maxCol) maxCol = j;
                }
            }
        }

        // Write the data to the CSV file
        for (int i = 0; i <= maxRow; ++i) 
		{
            for (int j = 0; j <= maxCol; ++j) 
			{
                if (sheet[i][j] != nullptr) 
				{
                    file << sheet[i][j]->getValue();
                }
                if (j != maxCol) file << ",";
            }
            file << endl;
        }

        file.close();
    }
};

// Main function to demonstrate the usage of the Spreadsheet class
int main() {
    Spreadsheet sheet(100, 100);

    // Insert cells into the sheet
    sheet.insertCell(0, 0, "int", "10");
    sheet.insertCell(0, 1, "float", "3.14");
    sheet.insertCell(1, 0, "string", "Hello");

    // Retrieve and print a cell value
    Cell* cell = sheet.getCell(0, 0);
    if (cell != nullptr) {
        cout << "Cell (0,0): " << cell->getValue() << endl;
    }

    // Delete a cell
    sheet.deleteCell(0, 0);

    // Save the sheet to a CSV file
    sheet.saveToCSV("spreadsheet.csv");

    return 0;
}

