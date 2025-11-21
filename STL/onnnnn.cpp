#include <bits/stdc++.h>
using namespace std;

struct Course {
    int courseID;
    string courseName;
};

struct Student {
    string name;
    int rollNumber;
    vector<Course> courses;
};

void displayStudentDetails(const Student& student) {
    cout << "Name: " << student.name << endl;
    cout << "Roll Number: " << student.rollNumber << endl;
    cout << "Courses: " << endl;
    for (const auto& course : student.courses) {
        cout << "  Course ID: " << course.courseID << ", Course Name: " << course.courseName << endl;
    }
}

int main() {
    vector<Student> students = {
        {"Mahir", 101, {{1, "DCOM"}, {2, "CA"}, {3, "CA"}}},
        {"Zawad", 102, {{1, "DCOM"}, {4, "Assembly"}, {5, "MATH"}}},
        {"Rubayet", 103, {{2, "DCOM"}, {3, "Assembly"}, {6, "MATH"}}},
        {"Likhon", 104, {{1, "ALGO"}, {5, "Assembly"}, {7, "MATH"}}},
        {"Pias", 105, {{2, "ALGO"}, {4, "Assembly"}, {8, "DRAWING"}}}
    };

    int choice;

    while (true) {

        cin >> choice;

        switch (choice) {
            case 1: {
                Student newStudent;
                int numCourses;

                cout << "Enter student name: ";
                cin.ignore();
                getline(cin, newStudent.name);

                cout << "Enter roll number: ";
                cin >> newStudent.rollNumber;

                cout << "Enter number of courses: ";
                cin >> numCourses;

                for (int i = 0; i < numCourses; ++i) {
                    Course newCourse;
                    cout << "Enter course ID: ";
                    cin >> newCourse.courseID;
                    cout << "Enter course name: ";
                    cin.ignore();
                    getline(cin, newCourse.courseName);
                    newStudent.courses.push_back(newCourse);
                }

                students.push_back(newStudent);
                cout << "Student data added successfully!" << endl;
                break;
            }

            case 2: {
                int rollNumber;
                cout << "Enter roll number of the student: ";
                cin >> rollNumber;

                bool found = false;
                for (auto& student : students) {
                    if (student.rollNumber == rollNumber) {
                        Course newCourse;
                        cout << "Enter new course ID: ";
                        cin >> newCourse.courseID;
                        cout << "Enter new course name: ";

                        cin.ignore();
                        getline(cin, newCourse.courseName);
                        student.courses.push_back(newCourse);
                        cout << "Course added successfully!" << endl;
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Student with roll number " << rollNumber << " not found!" << endl;
                }
                break;
            }

            case 3: {
                int rollNumber;
                cout << "Enter roll number: ";
                cin >> rollNumber;

                bool found = false;
                for (const auto& student : students) {
                    if (student.rollNumber == rollNumber) {
                        displayStudentDetails(student);
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Student with roll number " << rollNumber << " not found!" << endl;
                }
                break;
            }

            case 4: {
                cout << "All Students Information:" << endl;
                for (const auto& student : students) {
                    displayStudentDetails(student);
                }
                break;
            }

            case 5: {
                cout << "Exiting the program." << endl;
                return 0; // Exit the program
            }

            default: {
                cout << "Invalid choice! Please select a valid option." << endl;
                break;
            }
        }
    }
}
