// Project 2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Demetre Parker
// Version     : 1.0
// Description : CS300 Project Two - ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>

using namespace std;

//------------------------------------------------------------
// Course structure
//------------------------------------------------------------
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Global map (automatically sorts keys)
map<string, Course> courseMap;

//------------------------------------------------------------
// Convert text to uppercase
//------------------------------------------------------------
string toUpper(string text) {
    transform(text.begin(), text.end(), text.begin(), ::toupper);
    return text;
}

//------------------------------------------------------------
// Load courses from file
//------------------------------------------------------------
void loadData(string fileName) {

    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "\nError: Unable to open file.\n";
        return;
    }

    courseMap.clear();

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        vector<string> tokens;
        string token;

        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 2) {
            continue;
        }

        Course course;

        course.courseNumber = toUpper(tokens[0]);
        course.courseTitle = tokens[1];

        for (unsigned int i = 2; i < tokens.size(); i++) {
            course.prerequisites.push_back(
                toUpper(tokens[i])
            );
        }

        courseMap[course.courseNumber] = course;
    }

    file.close();

    cout << "\nCourse data loaded successfully.\n";
}

//------------------------------------------------------------
// Print all courses
//------------------------------------------------------------
void printCourseList() {

    if (courseMap.empty()) {
        cout << "\nLoad course data first.\n";
        return;
    }

    cout << "\nCourse List\n\n";

    for (auto entry : courseMap) {

        cout << entry.second.courseNumber
            << ", "
            << entry.second.courseTitle
            << endl;
    }
}

//------------------------------------------------------------
// Print one course
//------------------------------------------------------------
void printCourse(string courseNumber) {

    courseNumber = toUpper(courseNumber);

    auto course = courseMap.find(courseNumber);

    if (course == courseMap.end()) {
        cout << "\nCourse not found.\n";
        return;
    }

    cout << "\n"
        << course->second.courseNumber
        << ", "
        << course->second.courseTitle
        << endl;

    cout << "Prerequisites: ";

    if (course->second.prerequisites.empty()) {
        cout << "None";
    }
    else {

        for (unsigned int i = 0;
            i < course->second.prerequisites.size();
            i++) {

            string prereq = course->second.prerequisites[i];

            if (i != 0)

                cout << ", " << prereq;

            else
                cout << prereq;
        }

    }

    cout << endl;
}

//------------------------------------------------------------
// Main
//------------------------------------------------------------
int main() {

    int choice = 0;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner.\n";

    while (choice != 9) {

        cout << "\n";
        cout << "  1. Load Data Structure\n";
        cout << "  2. Print Course List\n";
        cout << "  3. Print Course\n";
        cout << "  9. Exit\n";

        cout << "\nWhat would you like to do? ";
        cin >> choice;

        switch (choice) {

        case 1:

            cout << "\nEnter file name: ";
            getline (cin,  fileName);// use it to consume the left over end of line.
            getline (cin, fileName);
            loadData(fileName);

            break;

        case 2:

            printCourseList();

            break;

        case 3:

            cout << "\nWhat course do you want to know about? ";
            cin >> courseNumber;

            printCourse(courseNumber);

            break;

        case 9:

            cout << "\nThank you for using the course planner!\n";

            break;

        default:

            cout << "\n"
                << choice
                << " is not a valid option.\n";
        }
    }

    return 0;
}