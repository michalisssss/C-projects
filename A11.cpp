#include <iostream>
#include <list>
#include <fstream>
#include <string>

using namespace std;

class Student {
private:
    string name;
    double grade;

public:
	Student(string name);
	~Student();
	double getGrade() const ;
	string getName() const;
	void setGrade(double newGrade);
};

Student::Student(string name)
{
   	this->name = name;
   	this->grade = 0;
}

Student::~Student() 
{
}

double Student::getGrade() const 
{ 
	return grade; 
}
	
string Student::getName() const
{ 
	return name; 
}

void Student::setGrade(double newGrade) 
{
    grade = newGrade;
}

class Gradebook {
private:
    list<Student> students;

public:
    void addStudent(const Student& newStudent) 
	{
        students.push_back(newStudent);
    }

    void addGrade(const string& studentName, double grade) 
	{
        for (list<Student>::iterator it = students.begin(); it != students.end(); ++it) 
		{
            if (it->getName() == studentName) 
			{
                it->setGrade(grade);
                return;
            }
        }
        cout << "Student not found!" << endl;
    }

    void exportToCSV(const string& filename) const 
	{
        ofstream file(filename);
        if (file.is_open()) {
            file << "Name,Grade,Semester\n";
            for (list<Student>::const_iterator it = students.begin(); it != students.end(); ++it) {
                file << it->getName() << "," << it->getGrade() << endl;
            }
            file.close();
            cout << "Data exported to " << filename << endl;
        } else {
            cout << "Failed to open file." << endl;
        }
    }
};

int main() {
    Gradebook gradebook;

    // Προσθήκη φοιτητών
    gradebook.addStudent(Student("John Doe"));
    gradebook.addStudent(Student("Jane Smith"));
    gradebook.addStudent(Student("Alice Johnson"));

    // Προσθήκη βαθμών
    gradebook.addGrade("John Doe", 8.5);
    gradebook.addGrade("Jane Smith", 9.0);
    gradebook.addGrade("Alice Johnson", 7.5);

    // Εξαγωγή βαθμολογιών σε CSV
    gradebook.exportToCSV("grades.csv");

    return 0;
}

