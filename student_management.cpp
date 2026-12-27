#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

const string DATA_FILE = "students.txt";

struct Student {
    int id{};
    string name;
    string course;
    int semester{};
    double marks{};
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a numeric value.\\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty() && value.find('|') == string::npos) {
            return value;
        }
        cout << "Input cannot be empty or contain the | character. Try again.\\n";
    }
}

vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file) return students;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idText, name, course, semesterText, marksText;

        if (getline(ss, idText, '|') &&
            getline(ss, name, '|') &&
            getline(ss, course, '|') &&
            getline(ss, semesterText, '|') &&
            getline(ss, marksText)) {
            try {
                Student s;
                s.id = stoi(idText);
                s.name = name;
                s.course = course;
                s.semester = stoi(semesterText);
                s.marks = stod(marksText);
                students.push_back(s);
            } catch (...) {
                // Skip any damaged or incomplete record.
            }
        }
    }
    return students;
}

bool saveStudents(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file) {
        cout << "Error: Could not open the data file for saving.\\n";
        return false;
    }

    for (const Student& s : students) {
        file << s.id << '|' << s.name << '|' << s.course << '|'
             << s.semester << '|' << fixed << setprecision(2) << s.marks << '\\n';
    }
    return true;
}

int findStudentIndex(const vector<Student>& students, int id) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void displayOne(const Student& s) {
    cout << left << setw(10) << s.id
         << setw(24) << s.name.substr(0, 22)
         << setw(20) << s.course.substr(0, 18)
         << setw(12) << s.semester
         << fixed << setprecision(2) << s.marks << '\\n';
}

void displayAll(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\\nNo student records found.\\n";
        return;
    }

    cout << "\\n==================== STUDENT RECORDS ====================\\n";
    cout << left << setw(10) << "ID"
         << setw(24) << "Name"
         << setw(20) << "Course"
         << setw(12) << "Semester"
         << "Marks\\n";
    cout << string(78, '-') << '\\n';
    for (const Student& s : students) displayOne(s);
}

void addStudent(vector<Student>& students) {
    cout << "\\n--- Add Student ---\\n";
    Student s;
    s.id = readInt("Enter student ID: ");

    if (findStudentIndex(students, s.id) != -1) {
        cout << "A student with this ID already exists.\\n";
        return;
    }

    s.name = readText("Enter student name: ");
    s.course = readText("Enter course/branch: ");

    do {
        s.semester = readInt("Enter semester (1-12): ");
        if (s.semester < 1 || s.semester > 12)
            cout << "Semester must be between 1 and 12.\\n";
    } while (s.semester < 1 || s.semester > 12);

    do {
        s.marks = readDouble("Enter marks (0-100): ");
        if (s.marks < 0 || s.marks > 100)
            cout << "Marks must be between 0 and 100.\\n";
    } while (s.marks < 0 || s.marks > 100);

    students.push_back(s);
    if (saveStudents(students))
        cout << "Student record added successfully.\\n";
}

void searchStudent(const vector<Student>& students) {
    cout << "\\n--- Search Student ---\\n";
    int id = readInt("Enter student ID to search: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student record not found.\\n";
        return;
    }

    cout << "\\nRecord found:\\n";
    cout << left << setw(10) << "ID" << setw(24) << "Name"
         << setw(20) << "Course" << setw(12) << "Semester" << "Marks\\n";
    cout << string(78, '-') << '\\n';
    displayOne(students[index]);
}

void updateStudent(vector<Student>& students) {
    cout << "\\n--- Update Student ---\\n";
    int id = readInt("Enter student ID to update: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student record not found.\\n";
        return;
    }

    Student& s = students[index];
    cout << "Enter new details. Current name: " << s.name << '\\n';
    s.name = readText("New name: ");
    s.course = readText("New course/branch: ");

    do {
        s.semester = readInt("New semester (1-12): ");
        if (s.semester < 1 || s.semester > 12)
            cout << "Semester must be between 1 and 12.\\n";
    } while (s.semester < 1 || s.semester > 12);

    do {
        s.marks = readDouble("New marks (0-100): ");
        if (s.marks < 0 || s.marks > 100)
            cout << "Marks must be between 0 and 100.\\n";
    } while (s.marks < 0 || s.marks > 100);

    if (saveStudents(students))
        cout << "Student record updated successfully.\\n";
}

void deleteStudent(vector<Student>& students) {
    cout << "\\n--- Delete Student ---\\n";
    int id = readInt("Enter student ID to delete: ");
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "Student record not found.\\n";
        return;
    }

    cout << "Delete record for " << students[index].name << "? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\\n');

    if (choice == 'y' || choice == 'Y') {
        students.erase(students.begin() + index);
        if (saveStudents(students))
            cout << "Student record deleted successfully.\\n";
    } else {
        cout << "Delete operation cancelled.\\n";
    }
}

void showMenu() {
    cout << "\\n========== STUDENT MANAGEMENT SYSTEM ==========\\n"
         << "1. Add Student\\n"
         << "2. Display All Students\\n"
         << "3. Search Student by ID\\n"
         << "4. Update Student\\n"
         << "5. Delete Student\\n"
         << "6. Exit\\n"
         << "================================================\\n";
}

int main() {
    vector<Student> students = loadStudents();
    cout << "Welcome to Student Management System\\n";

    while (true) {
        showMenu();
        int choice = readInt("Enter your choice (1-6): ");

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayAll(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6:
                cout << "Thank you for using the system. Goodbye!\\n";
                return 0;
            default:
                cout << "Invalid choice. Please select 1 to 6.\\n";
        }
    }
}
