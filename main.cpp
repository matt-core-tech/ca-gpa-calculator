#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

// Helper function to read a trimmed non-empty line of text
bool readString(string& value, const string& prompt) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            if (cin.eof()) {
                cout << "\nInput stream closed. Exiting.\n";
                exit(0);
            }
            cin.clear();
            continue;
        }
        // Remove trailing carriage returns if present (cross-platform CRLF)
        if (!value.empty() && value.back() == '\r') {
            value.pop_back();
        }
        if (!value.empty()) {
            return true;
        }
        cout << "Input cannot be empty. Please enter a valid value.\n";
    }
}

// Helper function to read a validated double score in range [minVal, maxVal]
double readScore(const string& prompt, double minVal = 0.0, double maxVal = 100.0) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid score! Please enter a value between " << minVal << " and " << maxVal << ".\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput stream closed. Exiting.\n";
                exit(0);
            }
            cout << "Invalid input! Please enter a numeric score.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Helper function to read a positive integer count
int readPositiveInt(const string& prompt, int minVal = 1) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Value must be at least " << minVal << ". Please try again.\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput stream closed. Exiting.\n";
                exit(0);
            }
            cout << "Invalid input! Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Helper function to read a boolean flag (1 for Yes, 0 for No)
bool readBoolean(const string& prompt) {
    int choice;
    while (true) {
        cout << prompt;
        if (cin >> choice) {
            if (choice == 1 || choice == 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return choice == 1;
            }
            cout << "Please enter 1 for Yes or 0 for No.\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput stream closed. Exiting.\n";
                exit(0);
            }
            cout << "Invalid input! Please enter 1 for Yes or 0 for No.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

class Student {
private:
    string name;
    string studentID;
    string programOfStudy;

public:
    void collectStudentInfo() {
        readString(name, "Enter your name: ");
        readString(studentID, "Enter your student ID: ");
        readString(programOfStudy, "Enter your program of study: ");
    }

    void displayStudentInfo() const {
        cout << "\nStudent Info:\n";
        cout << "Name: " << name << "\n";
        cout << "ID: " << studentID << "\n";
        cout << "Program of Study: " << programOfStudy << "\n";
    }
};

class Course {
private:
    string courseName;
    bool hasMidSemester;
    double assignment1, midSemesterExam, teamAssignment, teamPresentation;
    double assignment2, assignment3, discussion;
    double finalExam, caScore, finalScore;

public:
    void collectCourseInfo() {
        readString(courseName, "Enter course name: ");
        hasMidSemester = readBoolean("Does this course have a mid-semester exam? (1 for Yes, 0 for No): ");

        if (hasMidSemester) {
            assignment1 = readScore("Enter marks for Assignment 1 (out of 100): ");
            midSemesterExam = readScore("Enter marks for Mid-Semester Exam (out of 100): ");
            teamAssignment = readScore("Enter marks for Team Assignment (out of 100): ");
            teamPresentation = readScore("Enter marks for Team Presentation (out of 100): ");

            // CA total: 10% + 30% + 5% + 5% = 50 marks maximum
            caScore = (assignment1 * 0.10) + (midSemesterExam * 0.30) + (teamAssignment * 0.05) + (teamPresentation * 0.05);

            finalExam = readScore("Enter marks for Final Exam (out of 100): ");

            // Final Exam contributes remaining 50%
            finalScore = caScore + (finalExam * 0.50);
        } else {
            assignment1 = readScore("Enter marks for Assignment 1 (out of 100): ");
            assignment2 = readScore("Enter marks for Assignment 2 (out of 100): ");
            assignment3 = readScore("Enter marks for Assignment 3 (out of 100): ");
            discussion = readScore("Enter marks for Discussion Question (out of 100): ");

            // CA total: 10% + 10% + 10% + 5% = 35 marks maximum
            caScore = (assignment1 * 0.10) + (assignment2 * 0.10) + (assignment3 * 0.10) + (discussion * 0.05);

            finalExam = readScore("Enter marks for Final Exam (out of 100): ");

            // Final Exam contributes remaining 65% (assessment weight assumption: 35% CA + 65% Exam = 100%)
            finalScore = caScore + (finalExam * 0.65);
        }
    }

    double getFinalScore() const {
        return finalScore;
    }

    void displayCourseDetails() const {
        cout << "\nCourse: " << courseName << "\n";
        cout << fixed << setprecision(2);
        if (hasMidSemester) {
            cout << "Continuous Assessment (CA): " << caScore << "/50\n";
        } else {
            cout << "Continuous Assessment (CA): " << caScore << "/35\n";
        }
        cout << "Final Exam: " << finalExam << "/100\n";
        cout << "Final Score: " << finalScore << "/100\n";
    }
};

int main() {
    Student student;
    int numberOfCourses;
    double totalFinalScore = 0.0;

    student.collectStudentInfo();

    numberOfCourses = readPositiveInt("How many courses are you taking or have taken? ", 1);

    // Standard ISO C++ container
    vector<Course> courses(numberOfCourses);

    for (int i = 0; i < numberOfCourses; ++i) {
        cout << "\nCourse " << i + 1 << ":\n";
        courses[i].collectCourseInfo();
        totalFinalScore += courses[i].getFinalScore();
    }

    double overallScore = totalFinalScore / numberOfCourses;

    // Northrise University 4.33 GPA scale
    double overallGPA;
    if (overallScore >= 85.0) {
        overallGPA = 4.33;
    } else if (overallScore >= 80.0) {
        overallGPA = 4.0;
    } else if (overallScore >= 75.0) {
        overallGPA = 3.67;
    } else if (overallScore >= 70.0) {
        overallGPA = 3.33;
    } else if (overallScore >= 65.0) {
        overallGPA = 3.0;
    } else if (overallScore >= 60.0) {
        overallGPA = 2.67;
    } else if (overallScore >= 55.0) {
        overallGPA = 2.33;
    } else if (overallScore >= 50.0) {
        overallGPA = 2.0;
    } else {
        overallGPA = 0.0;
    }

    student.displayStudentInfo();

    cout << "\nCourses taken:\n";
    for (int i = 0; i < numberOfCourses; ++i) {
        courses[i].displayCourseDetails();
    }

    cout << fixed << setprecision(2);
    cout << "\nOverall Average Score: " << overallScore << "%\n";
    cout << "Overall GPA for all courses: " << overallGPA << "/4.33\n";

    if (overallGPA == 4.33) {
        cout << "Excellent! You have achieved the highest GPA.\n";
    } else if (overallGPA >= 3.0) {
        cout << "Good job! Keep up the good work.\n";
    } else if (overallGPA >= 2.0) {
        cout << "You passed, but there's room for improvement.\n";
    } else {
        cout << "Unfortunately, your overall GPA is low. Better luck next time.\n";
    }

    return 0;
}
