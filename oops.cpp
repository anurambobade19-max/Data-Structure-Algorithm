#include <iostream>
using namespace std;

class Student
{
private:
    int rollNo;
    string name;

public:
    void getData();
    void displayData();
};

void Student::getData()
{
    cout << "Enter Roll Number: ";
    cin >> rollNo;

    cout << "Enter Name: ";
    cin >> name;
}

void Student::displayData()
{
    cout << "\nStudent Details:" << endl;
    cout << "Roll Number: " << rollNo << endl;
    cout << "Name: " << name << endl;
}

int main()
{
    Student s1;

    s1.getData();
    s1.displayData();

    return 0;
}