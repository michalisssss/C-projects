#include <iostream>
#include <list>
#include <cstring>

using namespace std;

class Person {
protected:

public:
    Person() { 
	}
    virtual ~Person() 
	{
	}

    virtual void printAll(ostream &os) const
	{
		
	}
};

class Student : public Person {
	private:
		char* name;
		int sem;
	public:
		Student(const char* in_name, int in_sem);
		~Student();
		void printAll(ostream &os) const;
};

Student::Student(const char* in_name, int in_sem):
	Person()
{
	sem = in_sem;
	name = new char [strlen(in_name) + 1];
	strcpy(name, in_name);
}

Student::~Student()
{
	delete [] name;
}

void Student::printAll(ostream &os) const
{
	os << "Name: " << name << " " << "Semester: " << sem << endl;	
}

class Teacher : public Person {
	private:
		string name;
		string profession;	
	public:
		Teacher(string in_name, string in_profession);
		~Teacher();
		void printAll(ostream &os) const;
};

Teacher::Teacher(string in_name, string in_profession) : Person()
{
	name = in_name;
	profession = in_profession;
}

Teacher::~Teacher()
{
	
}

void Teacher::printAll(ostream &os) const
{
	os << "Name: " << name << " " << "Profession: " << profession << endl;	
}

list<Person*> makeList()
{
	list<Person*> people;
	
	people.push_back(new Teacher("Joe", "Ladders"));
	people.push_back(new Student("Larry", 6));
	people.push_back(new Student("John", 4));
	
	return people;
}

void printStudentAttributes(list<Person*> people)
{
	for(list<Person*>::iterator it = people.begin(); it != people.end(); ++it)
	{
		Student* student = dynamic_cast<Student*>(*it);
		if(student) student->printAll(cout);
	}
}

int main()
{
	list<Person*> people = makeList();
	
	printStudentAttributes(people);
	
	for(auto it = people.begin(); it != people.end(); it++)
	{
		delete *it;
	}

	return 0;
}
