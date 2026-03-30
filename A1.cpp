#include <iostream>
#include <sstream>

using namespace std;

class Time {
    private:
        int hours;
        int minutes;
        int seconds;
        
        void normalize() 
		{
            if (seconds >= 60) 
			{
                minutes += seconds / 60;
                seconds = seconds % 60;
            }
            if (minutes >= 60) 
			{
                hours += minutes / 60;
                minutes = minutes % 60;
            }
            if (hours >= 24) 
			{
                hours = hours % 24;
            }
        }
        
    public:
        Time(int hours, int minutes, int seconds) {
            this->hours = hours;
            this->minutes = minutes;
            this->seconds = seconds;
            normalize();
        }
        
        Time(const Time &ob) {
            this->hours = ob.hours;
            this->minutes = ob.minutes;
            this->seconds = ob.seconds;
        }
        
        Time operator+(int right) {
            Time result = *this;
            result.seconds += right;
            result.normalize();
            return result;
        }
        
        Time operator+(const Time &right) {
            Time result = *this;
            result.seconds += right.seconds;
            result.minutes += right.minutes;
            result.hours += right.hours;
            result.normalize();
            return result;
        }
        
        string toString() const {
            ostringstream oss;
            oss << hours << " wres, " << minutes << " lepta kai " << seconds << " deuterolepta";
            return oss.str();
        }
        
        bool operator==(const Time &right) const {
            return (hours == right.hours && minutes == right.minutes && seconds == right.seconds);
        }
};

int main() {
    Time t1(10, 45, 30);
    Time t2(2, 15, 50);
    
    cout << "t1: " << t1.toString() << endl;
    cout << "t2: " << t2.toString() << endl;
    
    Time t3 = t1 + 3600; // �������� 1 ���� �� ������������
    cout << "t1 + 3600 deuterolepta: " << t3.toString() << endl;
    
    Time t4 = t1 + t2;
    cout << "t1 + t2: " << t4.toString() << endl;
    
    if (t1 == t2) {
        cout << "t1==t2" << endl;
    } else {
        cout << "t1!=t2" << endl;
    }
    
    return 0;
}





