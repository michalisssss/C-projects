#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

class Date {
private:
    int day;
    int month;
    int year;

    void normalize(); // Δήλωση της normalize ως ιδιωτική
    bool isLeapYear(int year) const; // Δήλωση της isLeapYear ως ιδιωτική

public:
    Date(int day, int month, int year); // Δήλωση του κατασκευαστή
    Date(const Date &other); // Δήλωση του κατασκευαστή αντιγραφής

    Date operator+(int months) const; // Δήλωση του τελεστή +
    bool operator>(const Date &other) const; // Δήλωση του τελεστή >
    bool operator<(const Date &other) const; // Δήλωση του τελεστή <
    string toString() const; // Δήλωση της toString
};

// Ορισμός του κατασκευαστή
Date::Date(int day, int month, int year) : day(day), month(month), year(year) {
    normalize(); // Κανονικοποίηση της ημερομηνίας κατά την αρχικοποίηση
}

// Ορισμός του κατασκευαστή αντιγραφής
Date::Date(const Date &other) : day(other.day), month(other.month), year(other.year) {
    normalize(); // Κανονικοποίηση της ημερομηνίας κατά την αντιγραφή
}

// Ορισμός του τελεστή +
Date Date::operator+(int months) const {
    Date result = *this;
    result.month += months;
    while (result.month > 12) {
        result.month -= 12;
        result.year++;
    }
    result.normalize(); // Κανονικοποίηση μετά την τροποποίηση του μήνα
    return result;
}

// Ορισμός του τελεστή >
bool Date::operator>(const Date &other) const {
    if (year > other.year) return true;
    if (year == other.year && month > other.month) return true;
    if (year == other.year && month == other.month && day > other.day) return true;
    return false;
}

// Ορισμός του τελεστή <
bool Date::operator<(const Date &other) const {
    if (year < other.year) return true;
    if (year == other.year && month < other.month) return true;
    if (year == other.year && month == other.month && day < other.day) return true;
    return false;
}

// Ορισμός της toString
string Date::toString() const {
    ostringstream oss;
    oss << day << "/" << month << "/" << year;
    return oss.str();
}

// Ορισμός της isLeapYear (ιδιωτική)
bool Date::isLeapYear(int year) const {
    if (year % 4 == 0) 
	{
        if (year % 100 == 0) 
		{
            if (year % 400 == 0) 
				return true;
            else 
			{
				return false;	
			}
        } 
		else 
		{
			return true;
		}
    } 
	else 
	{
		return false;
	}
}

// Ορισμός της normalize (ιδιωτική)
void Date::normalize() {
    int maxDays;

    switch (month) {
        case 2: // Φεβρουάριος
            if (isLeapYear(year)) {
                maxDays = 29; // Δίσεκτο έτος
            } else {
                maxDays = 28; // Κανονικό έτος
            }
            break;
        case 4: case 6: case 9: case 11:
            maxDays = 30; // Απρίλιος, Ιούνιος, Σεπτέμβριος, Νοέμβριος
            break;
        default:
            maxDays = 31; // Όλοι οι υπόλοιποι μήνες
            break;
    }

    // Αν η ημέρα υπερβαίνει τον μέγιστο αριθμό, προσαρμόζεται
    if (day > maxDays) {
        day = maxDays;
    }
}

// Συνάρτηση για την ταξινόμηση ενός vector από ημερομηνίες
void sortDates(vector<Date> &dates) {
    sort(dates.begin(), dates.end());
}

int main() {
    vector<Date> dates;

    dates.push_back(Date(31, 8, 2021));
    dates.push_back(Date(23, 2, 2020));  // Δίσεκτο έτος
    dates.push_back(Date(5, 3, 2023));
    dates.push_back(Date(1, 11, 2022));

    Date d4 = dates[0] + 6; // Προσθήκη 6 μηνών στην πρώτη ημερομηνία
    cout << "New date after adding 6 months: " << d4.toString() << endl;

    // Ταξινόμηση του πίνακα
    sortDates(dates);

    // Εκτύπωση των ταξινομημένων ημερομηνιών
    cout << "Sorted dates:" << endl;
    for (int i = 0; i < dates.size(); ++i) {
        cout << dates[i].toString() << endl;
    }

    return 0;
}

