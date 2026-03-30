#ifndef MOBILEAPP_H
#define MOBILEAPP_H

#include <string>
#include <vector>
#include "Developer.h"

using namespace std;

class Developer; // Προκαθορισμός της κλάσης Developer

class MobileApp {
private:
    int appCode;
    string appName;
    float price;
    Developer* creator; // Δείκτης στον δημιουργό της εφαρμογής

public:
    // Κατασκευαστής
    MobileApp(int code, const string& name, float price, Developer* creator);
    // Αποδότης
    ~MobileApp();

    // Getters
    int getAppCode() const;
    string getAppName() const;
    float getPrice() const;
    Developer* getCreator() const;

    // Setters
    void setAppCode(int code);
    void setAppName(const string& name);
    void setPrice(float price);
    void setCreator(Developer* creator);

    // Εκτύπωση πληροφορίας εφαρμογής
    void print() const;
};

#endif

/////////////////////////////////////////////////////////////////


#include "MobileApp.h"
#include <iostream>

using namespace std;

// Κατασκευαστής
MobileApp::MobileApp(int code, const string& name, float price, Developer* creator)
    : appCode(code), appName(name), price(price), creator(creator) {}

// Αποδότης
MobileApp::~MobileApp() {
    // Δεν χρειάζεται να απελευθερώσουμε τη μνήμη του creator εδώ, 
    // καθώς το MobileApp δεν είναι υπεύθυνο για την απελευθέρωση της μνήμης του Developer
}

// Getters
int MobileApp::getAppCode() const { return appCode; }
string MobileApp::getAppName() const { return appName; }
float MobileApp::getPrice() const { return price; }
Developer* MobileApp::getCreator() const { return creator; }

// Setters
void MobileApp::setAppCode(int code) { appCode = code; }
void MobileApp::setAppName(const string& name) { appName = name; }
void MobileApp::setPrice(float price) { this->price = price; }
void MobileApp::setCreator(Developer* creator) { this->creator = creator; }

// Εκτύπωση πληροφορίας εφαρμογής
void MobileApp::print() const {
    cout << "App Code: " << appCode << endl;
    cout << "App Name: " << appName << endl;
    cout << "Price: $" << price << endl;
    cout << "Creator: " << (creator ? creator->getName() : "Unknown") << endl;
}


//////////////////////////////////////////////////////////////////////////////////////


#ifndef DEVELOPER_H
#define DEVELOPER_H

#include <string>
#include <vector>
#include "MobileApp.h"

using namespace std;

class MobileApp; // Προκαθορισμός της κλάσης MobileApp

class Developer {
private:
    string devCode;
    string devName;
    vector<MobileApp*> apps; // Συλλογή εφαρμογών που έχει δημιουργήσει

public:
    // Κατασκευαστής
    Developer(const string& code, const string& name);
    // Αποδότης
    ~Developer();

    // Getters
    string getCode() const;
    string getName() const;
    vector<MobileApp*> getApps() const;

    // Setters
    void setCode(const string& code);
    void setName(const string& name);
    void addApp(MobileApp* app);

    // Εκτύπωση πληροφορίας δημιουργού
    void print() const;
};

#endif

////////////////////////////////////////////////////
#include "Developer.h"
#include <iostream>

using namespace std;

// Κατασκευαστής
Developer::Developer(const string& code, const string& name)
    : devCode(code), devName(name) {}

// Αποδότης
Developer::~Developer() {
    // Δεν απελευθερώνουμε τη μνήμη των εφαρμογών εδώ γιατί δεν είναι υπεύθυνος για τη ζωή τους
}

// Getters
string Developer::getCode() const { return devCode; }
string Developer::getName() const { return devName; }
vector<MobileApp*> Developer::getApps() const { return apps; }

// Setters
void Developer::setCode(const string& code) { devCode = code; }
void Developer::setName(const string& name) { devName = name; }
void Developer::addApp(MobileApp* app) { apps.push_back(app); }

// Εκτύπωση πληροφορίας δημιουργού
void Developer::print() const {
    cout << "Developer Code: " << devCode << endl;
    cout << "Developer Name: " << devName << endl;
    cout << "Applications Created:" << endl;
    for (size_t i = 0; i < apps.size(); ++i) {
        apps[i]->print();
        cout << endl;
    }
}

//////////////////////////////////////////////////

#include <iostream>
#include "MobileApp.h"
#include "Developer.h"

using namespace std;

int main() {
    // Δημιουργία δημιουργών
    Developer* dev1 = new Developer("D001", "Alice");
    Developer* dev2 = new Developer("D002", "Bob");

    // Δημιουργία εφαρμογών
    MobileApp* app1 = new MobileApp(1001, "WeatherApp", 1.99f, dev1);
    MobileApp* app2 = new MobileApp(1002, "NoteApp", 0.99f, dev1);
    MobileApp* app3 = new MobileApp(1003, "FitnessApp", 2.99f, dev2);

    // Προσθήκη εφαρμογών στους δημιουργούς
    dev1->addApp(app1);
    dev1->addApp(app2);
    dev2->addApp(app3);

    // Εμφάνιση πληροφοριών
    cout << "Developer Information:" << endl;
    dev1->print();
    cout << endl;
    dev2->print();
    cout << endl;

    // Απελευθέρωση της μνήμης
    delete app1;
    delete app2;
    delete app3;
    delete dev1;
    delete dev2;

    return 0;
}

