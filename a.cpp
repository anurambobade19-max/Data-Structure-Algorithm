#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <limits>

// Function to compute average attendance
double computeAverage(const std::vector<int>& attendance) {
    if (attendance.empty()) return 0.0;
    
    double sum = 0;
    for (int days : attendance) {
        sum += days;
    }
    return sum / attendance.size();
}

// Function to find the highest attendance
int findHighest(const std::vector<int>& attendance) {
    if (attendance.empty()) return -1;
    
    int highest = attendance[0];
    for (int days : attendance) {
        if (days > highest) {
            highest = days;
        }
    }
    return highest;
}

// Function to find the lowest attendance
int findLowest(const std::vector<int>& attendance) {
    if (attendance.empty()) return -1;
    
    int lowest = attendance[0];
    for (int days : attendance) {
        if (days < lowest) {
            lowest = days;
        }
    }
    return lowest;
}

// Function to count students with zero attendance
int countZeroAttendance(const std::vector<int>& attendance) {
    int count = 0;
    for (int days : attendance) {
        if (days == 0) {
            count++;
        }
    }
    return count;
}

// Function to find the mode (most common attendance count)
int findMode(const std::vector<int>& attendance) {
    if (attendance.empty()) return -1;
    
    std::unordered_map<int, int> freqMap;
    int mode = attendance[0];
    int maxFreq = 0;
    
    for (int days : attendance) {
        freqMap[days]++;
        if (freqMap[days] > maxFreq) {
            maxFreq = freqMap[days];
            mode = days;
        }
    }
    return mode;
}

int main() {
    int n;
    std::cout << "Enter the number of students: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "Invalid student count.\n";
        return 0;
    }

    std::vector<int> attendance(n);
    std::cout << "Enter attendance (days present) for " << n << " students:\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> attendance[i];
    }

    // Output Results
    std::cout << "\n--- Attendance Analysis Report ---\n";
    std::cout << "a) Average Attendance: " << computeAverage(attendance) << " days\n";
    std::cout << "b) Highest Attendance: " << findHighest(attendance) << " days\n";
    std::cout << "   Lowest Attendance:  " << findLowest(attendance) << " days\n";
    std::cout << "c) Students with Zero Attendance: " << countZeroAttendance(attendance) << "\n";
    std::cout << "d) Mode (Most common attendance): " << findMode(attendance) << " days\n";

    return 0;
}