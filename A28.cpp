#include <iostream>
#include <vector>

using namespace std;

// Template κλάση Matrix
template<typename T>
class Matrix {
private:
    vector<vector<T>> matrix;
    int rows;
    int cols;

public:
    // Κατασκευαστής για αρχικοποίηση με διαστάσεις
    Matrix(int r, int c) {
        rows = r;
        cols = c;
        matrix.resize(rows, vector<T>(cols));
    }

    // Κατασκευαστής αντιγραφής
    Matrix(const Matrix& other) 
	{
        rows = other.rows;
        cols = other.cols;
        matrix = other.matrix;
    }

    // Εκχώρηση τιμής σε συγκεκριμένη θέση
    void setValue(int r, int c, const T& value) 
	{
            matrix[r][c] = value;
    }

    // Επιστροφή της τιμής συγκεκριμένης θέσης
    T getValue(int r, int c) const 
	{
            return matrix[r][c];
    }

    // Εύρεση και επιστροφή της μέγιστης τιμής
    T getMaxValue() const 
	{
        T maxValue = matrix[0][0];
        for (int i = 0; i < rows; i++) 
		{
            for (int j = 0; j < cols; j++) 
			{
                if (maxValue < matrix[i][j]) 
				{
                    maxValue = matrix[i][j];
                }
            }
        }
        return maxValue;
    }

    // Εισαγωγή ολόκληρης στήλης
    void insertColumn(int colIndex, const vector<T>& columnValues) 
	{
        for (int i = 0; i < rows; ++i) 
		{
            matrix[i].insert(matrix[i].begin() + colIndex, columnValues[i]);
        }
        ++cols;
    }

    // Εκτύπωση του πίνακα
    void print() const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};


// Απλή κλάση δεδομένων για επίδειξη
class Data {
public:
    int value;

    Data(int v = 0) : value(v) {}

    // Μέθοδος για επιστροφή της τιμής
    int getValue() const {
        return value;
    }

    // Υπερφόρτωση του τελεστή < για σύγκριση
    bool operator<(const Data& other) const {
        return value < other.value;
    }
};

// Υπερφόρτωση του τελεστή << για εκτύπωση της κλάσης Data
ostream& operator<<(ostream& os, const Data& data) {
    os << data.getValue();
    return os;
}

// Main function για επίδειξη της λειτουργικότητας
int main() {
        // Δημιουργία στιγμιότυπου Matrix με τύπο δεδομένων Data
        Matrix<Data> mat(3, 3);

        // Ρύθμιση τιμών
        mat.setValue(0, 0, Data(5));
        mat.setValue(0, 1, Data(3));
        mat.setValue(0, 2, Data(8));
        mat.setValue(1, 0, Data(1));
        mat.setValue(1, 1, Data(7));
        mat.setValue(1, 2, Data(2));
        mat.setValue(2, 0, Data(9));
        mat.setValue(2, 1, Data(4));
        mat.setValue(2, 2, Data(6));

        // Εκτύπωση αρχικού πίνακα
        cout << "Original Matrix:" << endl;
        mat.print();

        // Εύρεση και εκτύπωση της μέγιστης τιμής
        Data maxVal = mat.getMaxValue();
        cout << "Max Value: " << maxVal << endl;

        // Δημιουργία νέας στήλης και εισαγωγή στον πίνακα
        vector<Data> newColumn = { Data(10), Data(11), Data(12) };
        mat.insertColumn(1, newColumn);

        // Εκτύπωση του πίνακα μετά την εισαγωγή στήλης
        cout << "Matrix after inserting a new column:" << endl;
        mat.print();

        // Δημιουργία αντιγράφου του πίνακα
        Matrix<Data> matCopy(mat);

        // Εκτύπωση του αντιγράφου του πίνακα
        cout << "Copied Matrix:" << endl;
        matCopy.print();
    return 0;
}

