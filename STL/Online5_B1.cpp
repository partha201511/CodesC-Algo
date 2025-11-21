
#include <bits/stdc++.h>
using namespace std;

map<int, pair<string, double>> student;

void searchStudent() {
    int roll;
    cout << "Search roll: ";
    cin >> roll;
    auto it = student.find(roll);
    if (it == student.end()) {
        cout << "Student is not found" << endl;
    } else {
        cout << "Student Name: " << it->second.first << ", Roll: " << it->first << ", CGPA: " << it->second.second << endl;
    }
}

void printInfo() {
    cout << "Student List (Descending Order by Roll): " << endl;

    // Create a priority queue to store roll numbers in descending order
    priority_queue<int> pq;

    // Push all roll numbers into the priority queue
    for (const auto& entry : student) {
        pq.push(entry.first);
    }

    // Print student information in descending order of roll numbers
    while (!pq.empty()) {
        int roll = pq.top();
        pq.pop();
        cout << "Student Name: " << student[roll].first << ", Roll: " << roll << ", CGPA: " << student[roll].second << endl;
    }
}

void addInfo() {
    int roll;
    double cg;
    string name;

    cout << "Enter name: ";
    cin >> name;
    cout << "Enter roll: ";
    cin >> roll;
    cout << "Enter CG: ";
    cin >> cg;
    auto it = student.find(roll);
    if (it != student.end()) {
        cout << "That student information is already stored!" << endl;
    } else {
        student[roll] = {name, cg};
        cout << "Stored data" << endl;
    }
}

int main() {
    int choice;

    while (1) {
        cout << "Choose Operation to (1-4): ";
        cin >> choice;

        switch (choice) {
            case 1:
                addInfo();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                printInfo();
                break;

            case 4:
                cout << "Closing the program!";
                return 0;

            default:
                cout << "Error operation! Please choose (1-4)";
        }
    }
}
