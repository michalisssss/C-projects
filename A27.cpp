#include <iostream>
#include <cstdlib>

using namespace std;

template <typename T>
class Arr2d {
private:
    T** arr;
    int rows;
    int cols;

public:
    // Κατασκευαστής με καθορισμένο αριθμό γραμμών και στηλών
    Arr2d(int in_rows, int in_cols)
	{
		rows = in_rows;
		cols = in_cols;
        arr = new T*[rows];
        
        for (int i = 0; i < rows; ++i) 
		{
            arr[i] = new T[cols];
        }
    }

    // Αντιγραφή κατασκευαστής
    Arr2d(const Arr2d &other)
	{
		rows = other.rows;
		cols = other.cols;
		
        arr = new T*[rows];
        for (int i = 0; i < rows; ++i) 
		{
            arr[i] = new T[cols];
        }
        
        for(int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < cols; ++j) 
			{
                arr[i][j] = other.arr[i][j];
            }
        }
    }

    // Εκχώρηση μέσω του τελεστή =
    Arr2d& operator=(const Arr2d &right) {
        if (this != &right)
        {
        	// Απελευθέρωση μνήμης
        	for (int i = 0; i < rows; ++i)
			{
        	    delete[] arr[i];
        	}
        	delete[] arr;
	
    	    // Αντιγραφή νέων διαστάσεων και δεδομένων
    	    rows = right.rows;
			cols = right.cols;
        	arr = new T*[rows];
        
       		for (int i = 0; i < rows; ++i) 
			{
        	    arr[i] = new T[cols];
        	}
        
        	for(int i = 0; i < rows; ++i)
        	{
        	    for (int j = 0; j < cols; ++j) 
				{
        	        arr[i][j] = right.arr[i][j];
        	    }
        	}
        }
        return *this;
    }

    // Καταστροφέας
    ~Arr2d() 
	{
        for (int i = 0; i < rows; ++i) 
		{
            delete[] arr[i];
        }
        delete[] arr;
    }

    // Εκχώρηση τιμής σε συγκεκριμένη θέση
    void set(int row, int col, T value) 
	{
        if (row >= 0 && row < rows && col >= 0 && col < cols) 
		{
            arr[row][col] = value;
        } 
		else 
		{
            cout << "Λανθασμένη πρόσβαση στις συντεταγμένες!" << endl;
        }
    }

    // Επιστροφή τιμής από συγκεκριμένη θέση
    T get(int row, int col) const 
	{
        if (row >= 0 && row < rows && col >= 0 && col < cols) 
		{
            return arr[row][col];
        } 
		else 
		{
            cout << "Λανθασμένη πρόσβαση στις συντεταγμένες!" << endl;
            return T(); // Επιστροφή default τιμής του τύπου T
        }
    }

    // Αντικατάσταση τιμών μιας γραμμής
    void replaceRow(int row, T* newValues) 
	{
        if (row >= 0 && row < rows) 
		{
            for (int i = 0; i < cols; ++i) 
			{
                arr[row][i] = newValues[i];
            }
        } 
		else 
		{
            cout << "Λανθασμένη γραμμή!" << endl;
        }
    }

    // Εκτύπωση του πίνακα (προαιρετικό, για έλεγχο)
    void print() const
	{
        for (int i = 0; i < rows; ++i)
		{
            for (int j = 0; j < cols; ++j) 
			{
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main() {
	system("chcp 1253");
    // Δημιουργία πίνακα 2x3 με τιμές int
    Arr2d<int> arr(2, 3);
    
    // Εκχώρηση τιμών
    arr.set(0, 0, 1);
    arr.set(0, 1, 2);
    arr.set(0, 2, 3);
    arr.set(1, 0, 4);
    arr.set(1, 1, 5);
    arr.set(1, 2, 6);
    
    // Εκτύπωση πίνακα
    cout << "Αρχικός πίνακας:" << endl;
    arr.print();
    
    // Αντιγραφή πίνακα
    Arr2d<int> arrCopy = arr;
    cout << "Αντιγραμμένος πίνακας:" << endl;
    arrCopy.print();
    
    // Αλλαγή τιμών μιας γραμμής
    int newRowValues[3] = {7, 8, 9};
    arr.replaceRow(1, newRowValues);
    cout << "Πίνακας μετά την αντικατάσταση της δεύτερης γραμμής:" << endl;
    arr.print();
    
    return 0;
}

