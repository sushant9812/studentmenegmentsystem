#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    float marks;

    void input() {
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore(); // clear buffer
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() const {
        cout << "Roll No: " << rollNo << ", Name: " << name << ", Marks: " << marks << endl;
    }
};

// Save students to file
void saveToFile(const vector<Student>& students) {
    ofstream outFile("students.txt");
    for (const auto &s : students)
        outFile << s.rollNo << endl << s.name << endl << s.marks << endl;
    outFile.close();
}

// Load students from file
void loadFromFile(vector<Student>& students) {
    ifstream inFile("students.txt");
    if (!inFile) return; // file not found, skip

    Student s;
    while (inFile >> s.rollNo) {
        inFile.ignore();
        getline(inFile, s.name);
        inFile >> s.marks;
        inFile.ignore();
        students.push_back(s);
    }
    inFile.close();
}

void addStudent(vector<Student> &students) {
    Student s;
    s.input();
    students.push_back(s);
    saveToFile(students);
    cout << "Student added successfully!\n";
}

void displayAll(const vector<Student> &students) {
    if(students.empty()) {
        cout << "No students found!\n";
        return;
    }
    for (const auto &s : students)
        s.display();
}

void searchStudent(const vector<Student> &students) {
    int r;
    cout << "Enter Roll No to search: ";
    cin >> r;
    for (const auto &s : students) {
        if (s.rollNo == r) {
            cout << "Student Found:\n";
            s.display();
            return;
        }
    }
    cout << "Student not found!\n";
}

void updateStudent(vector<Student> &students) {
    int r;
    cout << "Enter Roll No to update: ";
    cin >> r;
    for (auto &s : students) {
        if (s.rollNo == r) {
            cout << "Enter new details:\n";
            s.input();
            saveToFile(students);
            cout << "Student updated successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

void deleteStudent(vector<Student> &students) {
    int r;
    cout << "Enter Roll No to delete: ";
    cin >> r;
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->rollNo == r) {
            students.erase(it);
            saveToFile(students);
            cout << "Student deleted successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

int main() {
    vector<Student> students;
    loadFromFile(students);

    int choice;
    do {
        cout << "\n---- Student Management System ----\n";
        cout << "1. Add Student\n2. Display All Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: addStudent(students); break;
            case 2: displayAll(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 6);

    return 0;
}
