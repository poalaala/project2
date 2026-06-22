#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct Student {
    string id;
    string name;
    int score;
};

template <class T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <class T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        clearInput();
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int findStudentIndex(const vector<Student>& students, const string& id) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void printStudentHeader() {
    cout << left << setw(14) << "ID"
         << setw(18) << "Name"
         << right << setw(8) << "Score" << '\n';
    cout << string(40, '-') << '\n';
}

void printStudent(const Student& student) {
    cout << left << setw(14) << student.id
         << setw(18) << student.name
         << right << setw(8) << student.score << '\n';
}

void addStudent(vector<Student>& students) {
    string id = readLine("Student ID: ");
    if (id.empty()) {
        cout << "ID cannot be empty.\n";
        return;
    }

    int existingIndex = findStudentIndex(students, id);
    if (existingIndex != -1) {
        cout << "This ID already exists. Add student canceled.\n";
        return;
    }

    string name = readLine("Student name: ");
    if (name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }

    int score = readInt("Score (0-100): ");
    if (score < 0 || score > 100) {
        cout << "Score must be between 0 and 100.\n";
        return;
    }

    students.push_back({id, name, score});
    cout << "Student added successfully.\n";
}

void listStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No student data yet.\n";
        return;
    }

    printStudentHeader();
    for (const Student& student : students) {
        printStudent(student);
    }
}

void sortByScore(vector<Student>& students) {
    if (students.empty()) {
        cout << "No student data to sort.\n";
        return;
    }

    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.score == b.score) {
            return a.id < b.id;
        }
        return a.score > b.score;
    });

    cout << "Students sorted by score from high to low.\n";
    listStudents(students);
}

void searchById(const vector<Student>& students) {
    string id = readLine("Search ID: ");
    int index = findStudentIndex(students, id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    printStudentHeader();
    printStudent(students[index]);
}

void showStatistics(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No student data for statistics.\n";
        return;
    }

    int total = 0;
    int highest = students[0].score;
    int lowest = students[0].score;
    int passed = 0;
    int failed = 0;

    for (const Student& student : students) {
        total += student.score;
        highest = getMax(highest, student.score);
        lowest = getMin(lowest, student.score);

        if (student.score >= 60) {
            ++passed;
        } else {
            ++failed;
        }
    }

    double average = static_cast<double>(total) / students.size();
    cout << fixed << setprecision(2);
    cout << "Average score: " << average << '\n';
    cout << "Highest score: " << highest << '\n';
    cout << "Lowest score: " << lowest << '\n';
    cout << "Passed: " << passed << '\n';
    cout << "Failed: " << failed << '\n';
}

void printMenu() {
    cout << "\nStudent Score Management System\n";
    cout << "1. Add student\n";
    cout << "2. List all students\n";
    cout << "3. Sort by score\n";
    cout << "4. Search by id\n";
    cout << "5. Show statistics\n";
    cout << "0. Exit\n";
}

int main() {
    vector<Student> students;

    while (true) {
        printMenu();
        int choice = readInt("Choose: ");

        switch (choice) {
            case 1:
                addStudent(students);
                break;
            case 2:
                listStudents(students);
                break;
            case 3:
                sortByScore(students);
                break;
            case 4:
                searchById(students);
                break;
            case 5:
                showStatistics(students);
                break;
            case 0:
                cout << "Goodbye.\n";
                return 0;
            default:
                cout << "Please choose a valid menu option.\n";
                break;
        }
    }
}
