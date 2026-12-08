#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Student {
private:
    int id{};
    string name;
    string course;
    double marks{};

public:
    Student() = default;

    Student(int studentId, string studentName, string studentCourse, double studentMarks)
        : id(studentId),
          name(std::move(studentName)),
          course(std::move(studentCourse)),
          marks(studentMarks) {}

    int getId() const { return id; }
    const string& getName() const { return name; }
    const string& getCourse() const { return course; }
    double getMarks() const { return marks; }

    void setName(const string& value) { name = value; }
    void setCourse(const string& value) { course = value; }
    void setMarks(double value) { marks = value; }
};

class StudentManager {
private:
    vector<Student> students;
    const string filename = "students.txt";

    static bool containsDelimiter(const string& value) {
        return value.find('|') != string::npos ||
               value.find('\n') != string::npos ||
               value.find('\r') != string::npos;
    }

    int findIndexById(int id) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getId() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    static void printStudent(const Student& student) {
        cout << left << setw(8) << student.getId()
             << setw(24) << student.getName()
             << setw(20) << student.getCourse()
             << fixed << setprecision(2) << student.getMarks() << '\n';
    }

    static void printTableHeader() {
        cout << left << setw(8) << "ID"
             << setw(24) << "Name"
             << setw(20) << "Course"
             << "Marks\n";
        cout << string(64, '-') << '\n';
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out) {
            throw runtime_error("Unable to open the data file for writing.");
        }

        for (const Student& student : students) {
            out << student.getId() << '|'
                << student.getName() << '|'
                << student.getCourse() << '|'
                << student.getMarks() << '\n';
        }

        if (!out) {
            throw runtime_error("An error occurred while saving student records.");
        }
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) {
            // The file is created automatically when the first record is saved.
            return;
        }

        string line;
        while (getline(in, line)) {
            try {
                const size_t p1 = line.find('|');
                const size_t p2 = line.find('|', p1 == string::npos ? p1 : p1 + 1);
                const size_t p3 = line.find('|', p2 == string::npos ? p2 : p2 + 1);

                if (p1 == string::npos || p2 == string::npos || p3 == string::npos) {
                    continue;
                }

                int id = stoi(line.substr(0, p1));
                string name = line.substr(p1 + 1, p2 - p1 - 1);
                string course = line.substr(p2 + 1, p3 - p2 - 1);
                double marks = stod(line.substr(p3 + 1));

                if (id > 0 && !name.empty() && !course.empty() &&
                    marks >= 0.0 && marks <= 100.0 &&
                    findIndexById(id) == -1) {
                    students.emplace_back(id, name, course, marks);
                }
            } catch (const exception&) {
                // Ignore malformed records and continue loading valid records.
            }
        }
    }

    static int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static double readMarks(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= 0.0 && value <= 100.0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid marks. Enter a value from 0 to 100.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static string readText(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);

            if (value.empty()) {
                cout << "This field cannot be empty.\n";
            } else if (containsDelimiter(value)) {
                cout << "Please do not use the | character or a new line.\n";
            } else {
                return value;
            }
        }
    }

public:
    StudentManager() {
        loadFromFile();
    }

    void addStudent() {
        int id = readInt("Enter student ID: ");
        if (id <= 0) {
            cout << "Student ID must be positive.\n";
            return;
        }
        if (findIndexById(id) != -1) {
            cout << "A student with this ID already exists.\n";
            return;
        }

        string name = readText("Enter student name: ");
        string course = readText("Enter course: ");
        double marks = readMarks("Enter marks (0-100): ");

        students.emplace_back(id, name, course, marks);
        saveToFile();
        cout << "Student record added successfully.\n";
    }

    void displayStudents() const {
        if (students.empty()) {
            cout << "No student records found.\n";
            return;
        }

        printTableHeader();
        for (const Student& student : students) {
            printStudent(student);
        }
    }

    void searchStudent() const {
        int id = readInt("Enter student ID to search: ");
        for (const Student& student : students) {
            if (student.getId() == id) {
                printTableHeader();
                printStudent(student);
                return;
            }
        }
        cout << "Student record not found.\n";
    }

    void updateStudent() {
        int id = readInt("Enter student ID to update: ");
        int index = findIndexById(id);

        if (index == -1) {
            cout << "Student record not found.\n";
            return;
        }

        cout << "Enter the updated details.\n";
        string name = readText("New name: ");
        string course = readText("New course: ");
        double marks = readMarks("New marks (0-100): ");

        students[static_cast<size_t>(index)].setName(name);
        students[static_cast<size_t>(index)].setCourse(course);
        students[static_cast<size_t>(index)].setMarks(marks);

        saveToFile();
        cout << "Student record updated successfully.\n";
    }

    void deleteStudent() {
        int id = readInt("Enter student ID to delete: ");
        int index = findIndexById(id);

        if (index == -1) {
            cout << "Student record not found.\n";
            return;
        }

        students.erase(students.begin() + index);
        saveToFile();
        cout << "Student record deleted successfully.\n";
    }

    void sortStudents() {
        cout << "\nSort by:\n1. Name\n2. Marks (highest first)\n";
        int choice = readInt("Choose an option: ");

        if (choice == 1) {
            sort(students.begin(), students.end(),
                 [](const Student& a, const Student& b) {
                     return a.getName() < b.getName();
                 });
        } else if (choice == 2) {
            sort(students.begin(), students.end(),
                 [](const Student& a, const Student& b) {
                     return a.getMarks() > b.getMarks();
                 });
        } else {
            cout << "Invalid sort option.\n";
            return;
        }

        cout << "Records sorted successfully.\n";
        displayStudents();
    }

    void run() {
        int choice;
        do {
            cout << "\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n"
                 << "1. Add student\n"
                 << "2. Display all students\n"
                 << "3. Search student by ID\n"
                 << "4. Update student\n"
                 << "5. Delete student\n"
                 << "6. Sort students\n"
                 << "0. Exit\n";

            choice = readInt("Enter your choice: ");

            try {
                switch (choice) {
                    case 1: addStudent(); break;
                    case 2: displayStudents(); break;
                    case 3: searchStudent(); break;
                    case 4: updateStudent(); break;
                    case 5: deleteStudent(); break;
                    case 6: sortStudents(); break;
                    case 0: cout << "Exiting program. Goodbye!\n"; break;
                    default: cout << "Invalid choice. Try again.\n";
                }
            } catch (const exception& ex) {
                cerr << "Error: " << ex.what() << '\n';
            }
        } while (choice != 0);
    }
};

int main() {
    try {
        StudentManager manager;
        manager.run();
    } catch (const exception& ex) {
        cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
