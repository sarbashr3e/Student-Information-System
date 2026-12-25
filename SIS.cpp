
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <limits>
#include <ctime>
#include <cctype>
#include <cstdlib>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

using namespace std;

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt) {
    string line;
    int value;

    while (true) {
        cout << prompt;

        if (!getline(cin, line)) {
            cout << "\nInput ended. Exiting.\n";
            exit(0);
        }

        stringstream ss(line);
        char extra;

        if (ss >> value && !(ss >> extra))
            return value;

        cout << "Please enter a valid whole number.\n";
    }
}

int currentYear() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);
    return localTime ? localTime->tm_year + 1900 : 2026;
}

bool isDigits(const string& value) {
    return !value.empty() &&
           all_of(value.begin(), value.end(),
                  [](unsigned char ch) { return isdigit(ch); });
}

class Student {
public:
    string roll_no;
    string name;
    string faculty;
    string course;
    string mobile_no;
    string admission_year;
    float gpa = 0.0f;

    void input(const vector<Student>& existingStudents,
               const string& excludeRoll = "") {
        while (true) {
            roll_no = readLine("Enter Roll No: ");

            if (roll_no.empty()) {
                cout << "Roll number cannot be empty.\n";
                continue;
            }

            bool duplicate = false;

            for (const Student& student : existingStudents) {
                if (student.roll_no == roll_no &&
                    student.roll_no != excludeRoll) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate)
                break;

            cout << "Roll number already exists! Enter another.\n";
        }

        do {
            name = readLine("Enter Name: ");

            if (name.empty())
                cout << "Name cannot be empty.\n";

        } while (name.empty());

        do {
            faculty = readLine("Enter Faculty: ");

            if (faculty.empty())
                cout << "Faculty cannot be empty.\n";

        } while (faculty.empty());

        do {
            course = readLine("Enter Course: ");

            if (course.empty())
                cout << "Course cannot be empty.\n";

        } while (course.empty());

        while (true) {
            mobile_no = readLine("Enter Mobile No (10 digits): ");

            if (mobile_no.length() != 10 ||
                mobile_no[0] != '9' ||
                !isDigits(mobile_no)) {
                cout << "Invalid mobile number! Use 10 digits starting with 9.\n";
                continue;
            }

            bool duplicate = false;

            for (const Student& student : existingStudents) {
                if (student.mobile_no == mobile_no &&
                    student.roll_no != excludeRoll) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate)
                break;

            cout << "Mobile number already exists! Enter another.\n";
        }

        while (true) {
            admission_year = readLine("Enter Admission Year: ");

            if (!isDigits(admission_year)) {
                cout << "Enter numeric year only.\n";
                continue;
            }

            try {
                size_t used = 0;
                int year = stoi(admission_year, &used);

                if (used == admission_year.length() &&
                    year >= 1900 && year <= currentYear()) {
                    break;
                }
            }
            catch (const exception&) {
            }

            cout << "Invalid admission year. Enter a year from 1900 to "
                 << currentYear() << ".\n";
        }

        while (true) {
            string line = readLine("Enter GPA (0 to 4): ");
            stringstream ss(line);
            float value;
            char extra;

            if ((ss >> value) && !(ss >> extra) &&
                value >= 0.0f && value <= 4.0f) {
                gpa = value;
                break;
            }

            cout << "Invalid GPA! Enter a number between 0 and 4.\n";
        }
    }
};

class StudentInformationSystem {
private:
    vector<Student> students;
    string role;

    string getHiddenPassword() {
        string password;
        cout << "Password: ";

#ifdef _WIN32
        while (true) {
            int ch = _getch();

            if (ch == 13) {
                cout << '\n';
                break;
            }
            else if (ch == 8) {
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";
                }
            }
            else if (ch >= 32 && ch <= 126) {
                password.push_back(static_cast<char>(ch));
                cout << '*';
            }
        }
#else
        termios oldSettings{}, newSettings{};

        if (tcgetattr(STDIN_FILENO, &oldSettings) == 0) {
            newSettings = oldSettings;
            newSettings.c_lflag &= static_cast<tcflag_t>(~ECHO);

            tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);

            getline(cin, password);

            tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
            cout << '\n';
        }
        else {
            getline(cin, password);
        }
#endif

        return password;
    }

    void printStudent(const Student& student) const {
        cout << "\nRoll No: " << student.roll_no
             << "\nName: " << student.name
             << "\nFaculty: " << student.faculty
             << "\nCourse: " << student.course
             << "\nMobile: " << student.mobile_no
             << "\nYear: " << student.admission_year
             << "\nGPA: " << fixed << setprecision(2) << student.gpa
             << "\n";
    }

    string getInput(const string& label) const {
        return readLine("Enter " + label + ": ");
    }

public:
    void login() {
        while (true) {
            cout << "\nSTUDENT INFORMATION SYSTEM\n";

            string username = readLine("Username: ");
            string password = getHiddenPassword();

            if (username == "admin" && password == "admin123") {
                role = "admin";
                cout << "Admin login successful.\n";
                return;
            }

            if (username == "user" && password == "user123") {
                role = "user";
                cout << "User login successful.\n";
                return;
            }

            cout << "Invalid credentials! Try again.\n";
        }
    }

    void saveToFile() const {
        ofstream file("students.txt");

        if (!file) {
            cout << "Error: Could not open students.txt for saving.\n";
            return;
        }

        file << students.size() << '\n';
        file << fixed << setprecision(2);

        for (const Student& student : students) {
            file << student.roll_no << '\n'
                 << student.name << '\n'
                 << student.faculty << '\n'
                 << student.course << '\n'
                 << student.mobile_no << '\n'
                 << student.admission_year << '\n'
                 << student.gpa << '\n';
        }

        if (!file)
            cout << "Error: A problem occurred while saving student records.\n";
    }

    void loadFromFile() {
        ifstream file("students.txt");

        if (!file)
            return;

        string countLine;

        if (!getline(file, countLine)) {
            cout << "Warning: Student data file is empty or invalid.\n";
            return;
        }

        size_t count = 0;

        try {
            size_t used = 0;
            count = stoull(countLine, &used);

            if (used != countLine.length() || count > 100000) {
                cout << "Warning: Invalid student count in data file.\n";
                return;
            }
        }
        catch (const exception&) {
            cout << "Warning: Invalid student count in data file.\n";
            return;
        }

        vector<Student> loadedStudents;

        for (size_t i = 0; i < count; ++i) {
            Student student;
            string gpaLine;

            if (!getline(file, student.roll_no) ||
                !getline(file, student.name) ||
                !getline(file, student.faculty) ||
                !getline(file, student.course) ||
                !getline(file, student.mobile_no) ||
                !getline(file, student.admission_year) ||
                !getline(file, gpaLine)) {

                cout << "Warning: Student data file is incomplete. "
                     << "Existing records were not replaced.\n";
                return;
            }

            stringstream ss(gpaLine);
            char extra;

            if (!(ss >> student.gpa) || (ss >> extra) ||
                student.gpa < 0.0f || student.gpa > 4.0f) {
                cout << "Warning: Invalid GPA in student data file.\n";
                return;
            }

            loadedStudents.push_back(student);
        }

        students.swap(loadedStudents);
    }

    void enterStudent() {
        Student student;

        cout << "\nEntering data for Student #"
             << students.size() + 1 << "\n\n";

        student.input(students);
        students.push_back(student);

        saveToFile();

        cout << "Student record added successfully.\n";
    }

    void showStudents() const {
        if (students.empty()) {
            cout << "No records available.\n";
            return;
        }

        const int w_roll = 10;
        const int w_name = 20;
        const int w_faculty = 15;
        const int w_course = 15;
        const int w_mobile = 15;
        const int w_year = 10;
        const int w_gpa = 6;

        auto printLine = [&]() {
            cout << "+"
                 << string(w_roll, '-') << "+"
                 << string(w_name, '-') << "+"
                 << string(w_faculty, '-') << "+"
                 << string(w_course, '-') << "+"
                 << string(w_mobile, '-') << "+"
                 << string(w_year, '-') << "+"
                 << string(w_gpa, '-') << "+\n";
        };

        printLine();

        cout << "|" << left << setw(w_roll) << "Roll"
             << "|" << setw(w_name) << "Name"
             << "|" << setw(w_faculty) << "Faculty"
             << "|" << setw(w_course) << "Course"
             << "|" << setw(w_mobile) << "Mobile"
             << "|" << setw(w_year) << "Year"
             << "|" << right << setw(w_gpa) << "GPA" << "|\n";

        printLine();

        for (const Student& student : students) {
            cout << "|" << left << setw(w_roll) << student.roll_no
                 << "|" << setw(w_name) << student.name
                 << "|" << setw(w_faculty) << student.faculty
                 << "|" << setw(w_course) << student.course
                 << "|" << setw(w_mobile) << student.mobile_no
                 << "|" << setw(w_year) << student.admission_year
                 << "|" << right << setw(w_gpa) << fixed
                 << setprecision(2) << student.gpa << "|\n";

            printLine();
        }
    }

    void searchStudent() const {
        int choice = readInt(
            "1. Search by Roll\n"
            "2. Search by Name\n"
            "Choice: "
        );

        string query;

        if (choice == 1)
            query = getInput("Roll No");
        else if (choice == 2)
            query = getInput("Name");
        else {
            cout << "Invalid choice!\n";
            return;
        }

        for (const Student& student : students) {
            if ((choice == 1 && student.roll_no == query) ||
                (choice == 2 && student.name == query)) {
                printStudent(student);
                return;
            }
        }

        cout << "Student not found!\n";
    }

    void updateStudent() {
        string roll = getInput("Roll No to update");

        for (Student& student : students) {
            if (student.roll_no == roll) {
                cout << "\nOld data:\n";
                printStudent(student);

                Student updatedStudent;
                updatedStudent.input(students, student.roll_no);

                student = updatedStudent;

                saveToFile();

                cout << "Student record updated successfully.\n";
                return;
            }
        }

        cout << "Student not found!\n";
    }

    void deleteStudent() {
        string roll = getInput("Roll No to delete");

        auto it = remove_if(
            students.begin(),
            students.end(),
            [&](const Student& student) {
                return student.roll_no == roll;
            }
        );

        if (it != students.end()) {
            students.erase(it, students.end());
            saveToFile();
            cout << "Record deleted successfully.\n";
        }
        else {
            cout << "Student not found.\n";
        }
    }

    void menu() {
        while (true) {
            cout << "\nMENU (" << role << ")\n";

            if (role == "admin") {
                cout << "1. Enter Student Data\n"
                     << "2. Show All Students\n"
                     << "3. Search Student\n"
                     << "4. Update Student\n"
                     << "5. Delete Student\n"
                     << "6. Exit\n";

                int choice = readInt("Choice: ");

                switch (choice) {
                    case 1:
                        enterStudent();
                        break;

                    case 2:
                        showStudents();
                        break;

                    case 3:
                        searchStudent();
                        break;

                    case 4:
                        updateStudent();
                        break;

                    case 5:
                        deleteStudent();
                        break;

                    case 6:
                        cout << "Exiting Student Information System.\n";
                        return;

                    default:
                        cout << "Invalid choice! Please try again.\n";
                }
            }
            else {
                cout << "1. Show All Students\n"
                     << "2. Search Student\n"
                     << "3. Exit\n";

                int choice = readInt("Choice: ");

                switch (choice) {
                    case 1:
                        showStudents();
                        break;

                    case 2:
                        searchStudent();
                        break;

                    case 3:
                        cout << "Exiting Student Information System.\n";
                        return;

                    default:
                        cout << "Invalid choice! Please try again.\n";
                }
            }
        }
    }
};

int main() {
    StudentInformationSystem sis;

    sis.loadFromFile();
    sis.login();
    sis.menu();

    return 0;
}