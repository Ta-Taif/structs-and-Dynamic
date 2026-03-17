#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// struct for each student
struct Student {
    string name;
    int id;
    int* scores;   // dynamic array
    double avg;
    char grade;
};

// function to read data
Student* readData(ifstream& in, int& numStudents, int& numTests) {
    in >> numStudents >> numTests;

    Student* arr = new Student[numStudents];

    for (int i = 0; i < numStudents; i++) {
        in >> arr[i].name >> arr[i].id;

        arr[i].scores = new int[numTests];
        for (int t = 0; t < numTests; t++) {
            in >> arr[i].scores[t];
        }
    }

    return arr;
}

// get averages
void computeAverages(Student students[], int n, int tests) {
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int t = 0; t < tests; t++) {
            sum += students[i].scores[t];
        }
        students[i].avg = static_cast<double>(sum) / tests;
    }
}

// assign letter grades
void assignGrades(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        double a = students[i].avg;

        if (a >= 90) students[i].grade = 'A';
        else if (a >= 80) students[i].grade = 'B';
        else if (a >= 70) students[i].grade = 'C';
        else if (a >= 60) students[i].grade = 'D';
        else students[i].grade = 'F';
    }
}

// print report
void printReport(Student students[], int n, int tests) {
    cout << left << setw(12) << "Name"
        << setw(8) << "ID";

    for (int t = 0; t < tests; t++) {
        cout << setw(7) << ("T" + to_string(t + 1));
    }

    cout << setw(10) << "Avg"
        << setw(6) << "Grade" << endl;

    cout << string(12 + 8 + tests * 7 + 10 + 6, '-') << endl;

    cout << fixed << setprecision(2);

    for (int i = 0; i < n; i++) {
        cout << left << setw(12) << students[i].name
            << setw(8) << students[i].id;

        for (int t = 0; t < tests; t++) {
            cout << setw(7) << students[i].scores[t];
        }

        cout << setw(10) << students[i].avg
            << setw(6) << students[i].grade << endl;
    }
}

int main() {

    ifstream in("student_data.txt");
    if (!in) {
        cout << "could not open file\n";
        return 1;
    }

    int numStudents, numTests;

    Student* list = readData(in, numStudents, numTests);
    in.close();

    computeAverages(list, numStudents, numTests);
    assignGrades(list, numStudents);

    printReport(list, numStudents, numTests);

    // cleanup
    for (int i = 0; i < numStudents; i++) {
        delete[] list[i].scores;
    }
    delete[] list;

    return 0;
}
