#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>

using namespace std;

class Student {
private:
    int AM;
    char* name;
    int semester;
    bool isActive;

public:
    Student(int am, const char* name, int semester, bool isActive);
    ~Student();

    int getAM() const;
    const char* getName() const;
    bool getIsActive() const;
};

Student::Student(int am, const char* name, int semester, bool isActive)
    : AM(am), semester(semester), isActive(isActive) {
    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);
}

Student::~Student() {
    delete[] name;
}

int Student::getAM() const {
    return AM;
}

const char* Student::getName() const {
    return name;
}

bool Student::getIsActive() const {
    return isActive;
}

vector<Student> readStudentsFromCSV(const string& filename) {
    vector<Student> students;
    fstream reader(filename.c_str(), ios::in);
    string line;
    
    if (!reader.is_open()) {
        cerr << "Could not open the file!" << endl;
        return students;
    }
    
    while (getline(reader, line)) {
        istringstream ss(line);
        string token;
        int am, semester;
        char name[100];
        bool isActive;

        getline(ss, token, ','); // DIABAZEI MEXRI TO COMMA
        am = stoi(token);

        getline(ss, token, ',');
        strcpy(name, token.c_str());

        getline(ss, token, ',');
        semester = stoi(token);

        getline(ss, token, ',');
        isActive = stoi(token);

        Student student(am, name, semester, isActive);
		students.push_back(student);

    }

    reader.close();
    return students;
}

void printActiveStudents(const vector<Student>& students) {
	cout << "Active students:" << endl;
    for (const auto& student : students) {
        if (student.getIsActive()) {
            cout << "AM: " << student.getAM() << ", Name: " << student.getName() << endl;
        }
    }
}

int main() {
    vector<Student> students = readStudentsFromCSV("students.csv");
    printActiveStudents(students);

    return 0;
}





