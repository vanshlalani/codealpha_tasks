#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

struct Course
{
    string grade;
    double gradePoint;
    int creditHours;
};


double gradeToPoint(string grade)
{
    if (grade == "A")
        return 4.0;
    if (grade == "B")
        return 3.0;
    if (grade == "C")
        return 2.0;
    if (grade == "D")
        return 1.0;
    if (grade == "F")
        return 0.0;
    return -1;
}

int main()
{
    int numCourses;
    cout << "Enter number of courses: ";
    cin >> numCourses;

    vector<Course> courses(numCourses);
    double totalCredits = 0, totalGradePoints = 0;

    for (int i = 0; i < numCourses; i++)
    {
        cout << "\nCourse " << i + 1 << " details:\n";
        cout << "Enter grade (A, B, C, D, F): ";
        cin >> courses[i].grade;
        cout << "Enter credit hours: ";
        cin >> courses[i].creditHours;

        courses[i].gradePoint = gradeToPoint(courses[i].grade);

        totalCredits += courses[i].creditHours;
        totalGradePoints += courses[i].gradePoint * courses[i].creditHours;
    }

    double GPA = (totalCredits > 0) ? totalGradePoints / totalCredits : 0;

    cout << fixed << setprecision(2);
    cout << "\n--- Semester Report ---\n";
    for (int i = 0; i < numCourses; i++)
    {
        cout << "Course " << i + 1
        << " | Grade: " << courses[i].grade
        << " | Credit Hours: " << courses[i].creditHours << endl;
    }

    cout << "Total Credits: " << totalCredits << endl;
    cout << "Semester GPA: " << GPA << endl;
    cout << "Overall CGPA (same as GPA here): " << GPA << endl;

    return 0;
}
