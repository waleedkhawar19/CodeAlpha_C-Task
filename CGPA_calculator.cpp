#include <iostream>
#include <iomanip>
using namespace std;


float convertGradeToGPA(string grade) {
    if (grade == "A") return 4.0;
    else if (grade == "A-") return 3.7;2
    else if (grade == "B+") return 3.3;
    else if (grade == "B") return 3.0;
    else if (grade == "B-") return 2.7;
    else if (grade == "C+") return 2.3;
    else if (grade == "C") return 2.0;
    else if (grade == "C-") return 1.7;
    else if (grade == "D") return 1.0;
    else if (grade == "F") return 0.0;
    else return -1.0; 
}

int main() {
    int numCourses;
    string courseNames[50];
    string grades[50];
    float credits[50];
    float totalCredits = 0, totalGradePoints = 0;

    cout << "Enter number of courses: ";
    cin >> numCourses;

    
    for (int i = 0; i < numCourses; i++) {
        cout << "\nEnter details for Course " << i + 1 << ":\n";

        cout << "Course Name: ";
        getline(cin, courseNames[i]);

        cout << "Grade (A, B+, C, etc.): ";
        cin >> grades[i];

        float gpa = convertGradeToGPA(grades[i]);
        while (gpa == -1.0) {
            cout << "Invalid grade! Enter again (A, B+, C, etc.): ";
            cin >> grades[i];
            gpa = convertGradeToGPA(grades[i]);
        }

        cout << "Credit Hours: ";
        cin >> credits[i];

        totalCredits += credits[i];
        totalGradePoints += gpa * credits[i];
    }

    
    float CGPA = totalGradePoints / totalCredits;

    cout << "\n--- Course Grades ---\n";
    cout << left << setw(20) << "Course"
         << setw(10) << "Grade"
         << setw(15) << "Credit Hours" << endl;

    for (int i = 0; i < numCourses; i++) {
        cout << left << setw(20) << courseNames[i]
             << setw(10) << grades[i]
             << setw(15) << credits[i] << endl;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Credits: " << totalCredits << endl;
    cout << "Total Grade Points: " << totalGradePoints << endl;
    cout << "Final CGPA: " << CGPA << endl;

    return 0;
}
