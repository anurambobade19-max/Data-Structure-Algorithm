#include <iostream>
using namespace std;

int main() {
    int n, attendance[100], sum = 0, highest, lowest, zeroCount = 0;
    float average;
    int mode = 0, maxFreq = 0;

    cout << "Enter number of students: ";
    cin >> n;

    cout << "Enter attendance: " << endl;
    for (int i = 0; i < n; i++) {
        cin >> attendance[i];
    }

    highest = attendance[0];
    lowest = attendance[0];

    for (int i = 0; i < n; i++) {
        sum += attendance[i];

        if (attendance[i] > highest) {
            highest = attendance[i];
        }

        if (attendance[i] < lowest) {
            lowest = attendance[i];
        }

        if (attendance[i] == 0) {
            zeroCount++;
        }
    }

    average = (float)sum / n;

    // Find mode using nested loops
    for (int i = 0; i < n; i++) {
        int freq = 0;
        for (int j = 0; j < n; j++) {
            if (attendance[j] == attendance[i]) {
                freq++;
            }
        }
        if (freq > maxFreq) {
            maxFreq = freq;
            mode = attendance[i];
        }
    }

    cout << "\nAverage Attendance = " << average << endl;
    cout << "Highest = " << highest << endl;
    cout << "Lowest = " << lowest << endl;
    cout << "Zero Attendance = " << zeroCount << endl;
    cout << "Mode = " << mode << endl;

    return 0;
}