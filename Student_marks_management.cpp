#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

const float MAX_UT1   = 20.0f;
const float MAX_UT2   = 20.0f;
const float MAX_MID   = 30.0f;
const float MAX_FINAL = 30.0f;
const float MAX_TOTAL = 100.0f;

struct Student {
    int roll;
    string name;
    float ut1;
    float ut2;
    float mid;
    float finalExam;
    float total;
    float percentage;
    char grade;
};

char calculateGrade(float percentage) {
    if (percentage >= 90.0f) return 'A';
    else if (percentage >= 80.0f) return 'B';
    else if (percentage >= 70.0f) return 'C';
    else if (percentage >= 60.0f) return 'D';
    else return 'F';
}

void recompute(Student &s) {
    s.total = s.ut1 + s.ut2 + s.mid + s.finalExam;
    s.percentage = (s.total / MAX_TOTAL) * 100.0f;
    s.grade = calculateGrade(s.percentage);
}

class UserSession {
public:
    string username;
    string role;

    bool login() {
        const int MAX_ATTEMPTS = 4;

        for (int attempt = 1; attempt <= MAX_ATTEMPTS; ++attempt) {
            string inputUser, inputPass;
            cout << "=============================\n";
            cout << "       LOGIN SCREEN (" << attempt << "/" << MAX_ATTEMPTS << ")\n";
            cout << "=============================\n";
            cout << "Enter username: ";
            cin >> inputUser;
            cout << "Enter password: ";
            cin >> inputPass;

            ifstream fin("credentials.txt");
            if (!fin.is_open()) {
                cout << "\nError: credentials.txt file not found.\n";
                cout << "Please create credentials.txt in the same folder.\n";
                return false;
            }

            string fileUser, filePass, fileRole;
            bool matched = false;

            while (fin >> fileUser >> filePass >> fileRole) {
                if (inputUser == fileUser && inputPass == filePass) {
                    matched = true;
                    username = fileUser;
                    role = fileRole;
                    break;
                }
            }

            fin.close();

            if (matched) {
                cout << "\nLogin successful. Welcome " << username 
                     << " (" << role << ")\n\n";
                return true;
            } else {
                cout << "\nInvalid username or password.\n";
                if (attempt < MAX_ATTEMPTS) {
                    cout << "Please try again. Attempts remaining: " 
                         << (MAX_ATTEMPTS - attempt) << "\n\n";
                } else {
                    cout << "Too many invalid attempts. Login locked. Exiting...\n";
                }
            }
        }
        return false;
    }
};

class StudentSystem {
private:
    vector<Student> records;

    float inputMarks(const string &label, float maxMarks) {
        float m;
        while (true) {
            cout << label;
            cin >> m;

            if (!cin) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            if (m < 0.0f || m > maxMarks) {
                cout << "Marks must be between 0 and " << maxMarks << ". Try again.\n";
                continue;
            }
            return m;
        }
    }

    Student* findStudentByRoll(int roll) {
        for (auto &s : records) {
            if (s.roll == roll) return &s;
        }
        return nullptr;
    }

public:
    StudentSystem() {
        loadStudents();
    }

    void loadStudents() {
        ifstream fin("students.txt");
        if (!fin.is_open()) {
            // No file yet, that's fine
            return;
        }

        Student s;
        while (fin >> s.roll >> s.name >> s.ut1 >> s.ut2 >> s.mid >> s.finalExam) {
            recompute(s);
            records.push_back(s);
        }
        fin.close();
    }

    void saveStudents() {
        ofstream fout("students.txt");
        if (!fout.is_open()) {
            cout << "Error: Could not open students.txt for writing.\n";
            return;
        }

        for (const auto &s : records) {
            fout << s.roll << " " << s.name << " "
                 << s.ut1 << " " << s.ut2 << " "
                 << s.mid << " " << s.finalExam << "\n";
        }
        fout.close();
    }

    void addStudent() {
        cout << "\n--------- ADD NEW STUDENT ---------\n";
        Student s;

        cout << "Enter student roll number (integer): ";
        cin >> s.roll;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid roll number input.\n";
            return;
        }

        if (findStudentByRoll(s.roll) != nullptr) {
            cout << "A student with this roll number already exists. Aborting.\n";
            return;
        }

        cout << "Enter student name (single word, no spaces): ";
        cin >> s.name;

        s.ut1       = inputMarks("Enter Unit Test 1 marks (out of 20): ", MAX_UT1);
        s.ut2       = inputMarks("Enter Unit Test 2 marks (out of 20): ", MAX_UT2);
        s.mid       = inputMarks("Enter Mid Exam marks (out of 30): ", MAX_MID);
        s.finalExam = inputMarks("Enter Final Exam marks (out of 30): ", MAX_FINAL);

        recompute(s);
        records.push_back(s);
        saveStudents();

        cout << "\nStudent added successfully.\n";
        cout << "Total Marks: " << s.total << " / " << MAX_TOTAL << "\n";
        cout << fixed << setprecision(2);
        cout << "Percentage: " << s.percentage << "%\n";
        cout << "Grade: " << s.grade << "\n";
    }

    void displayStudentDetails(const Student &s) {
        cout << "\n------------------------------\n";
        cout << "Roll Number   : " << s.roll << "\n";
        cout << "Name          : " << s.name << "\n";
        cout << "Unit Test 1   : " << s.ut1 << " / " << MAX_UT1 << "\n";
        cout << "Unit Test 2   : " << s.ut2 << " / " << MAX_UT2 << "\n";
        cout << "Mid Exam      : " << s.mid << " / " << MAX_MID << "\n";
        cout << "Final Exam    : " << s.finalExam << " / " << MAX_FINAL << "\n";
        cout << "Total Marks   : " << s.total << " / " << MAX_TOTAL << "\n";
        cout << fixed << setprecision(2);
        cout << "Percentage    : " << s.percentage << "%\n";
        cout << "Grade         : " << s.grade << "\n";
        cout << "------------------------------\n";
    }

    void displayAllStudents() {
        cout << "\n========== ALL STUDENT RECORDS ==========\n";
        if (records.empty()) {
            cout << "No student records available.\n";
            return;
        }

        cout << left << setw(8) << "Roll"
             << setw(15) << "Name"
             << setw(8) << "UT1"
             << setw(8) << "UT2"
             << setw(8) << "Mid"
             << setw(8) << "Final"
             << setw(10) << "Total"
             << setw(12) << "Percent"
             << setw(6)  << "Grade"
             << "\n";

        cout << string(80, '-') << "\n";

        for (const auto &s : records) {
            cout << left << setw(8) << s.roll
                 << setw(15) << s.name
                 << setw(8) << s.ut1
                 << setw(8) << s.ut2
                 << setw(8) << s.mid
                 << setw(8) << s.finalExam
                 << setw(10) << s.total
                 << setw(12) << fixed << setprecision(2) << s.percentage
                 << setw(6)  << s.grade
                 << "\n";
        }
    }

    void searchStudent() {
        cout << "\n--------- SEARCH STUDENT ---------\n";
        cout << "Enter roll number to search: ";
        int r;
        cin >> r;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid roll number.\n";
            return;
        }

        Student *s = findStudentByRoll(r);
        if (s == nullptr) {
            cout << "No student found with this roll number.\n";
        } else {
            cout << "Student record found.\n";
            displayStudentDetails(*s);
        }
    }

    void updateStudent() {
        cout << "\n--------- UPDATE STUDENT ---------\n";
        cout << "Enter roll number to update: ";
        int r;
        cin >> r;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid roll number.\n";
            return;
        }

        Student *s = findStudentByRoll(r);
        if (s == nullptr) {
            cout << "No student found with this roll number.\n";
            return;
        }

        cout << "Existing details:";
        displayStudentDetails(*s);

        cout << "\nEnter new marks for this student.\n";
        s->ut1       = inputMarks("Enter Unit Test 1 marks (out of 20): ", MAX_UT1);
        s->ut2       = inputMarks("Enter Unit Test 2 marks (out of 20): ", MAX_UT2);
        s->mid       = inputMarks("Enter Mid Exam marks (out of 30): ", MAX_MID);
        s->finalExam = inputMarks("Enter Final Exam marks (out of 30): ", MAX_FINAL);

        recompute(*s);
        saveStudents();

        cout << "\nRecord updated successfully.\n";
        displayStudentDetails(*s);
    }

    void deleteStudent() {
        cout << "\n--------- DELETE STUDENT ---------\n";
        cout << "Enter roll number to delete: ";
        int r;
        cin >> r;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid roll number.\n";
            return;
        }

        for (auto it = records.begin(); it != records.end(); ++it) {
            if (it->roll == r) {
                records.erase(it);
                saveStudents();
                cout << "Record deleted successfully.\n";
                return;
            }
        }

        cout << "No student found with this roll number.\n";
    }

    void showReports() {
        cout << "\n========= CLASS REPORTS & STATISTICS =========\n";
        if (records.empty()) {
            cout << "No student records available to generate reports.\n";
            return;
        }

        float sumTotal = 0.0f;
        float sumPercent = 0.0f;
        const Student *highest = &records[0];
        const Student *lowest  = &records[0];

        int countA = 0, countB = 0, countC = 0, countD = 0, countF = 0;

        for (const auto &s : records) {
            sumTotal += s.total;
            sumPercent += s.percentage;

            if (s.total > highest->total) highest = &s;
            if (s.total < lowest->total)  lowest = &s;

            switch (s.grade) {
                case 'A': countA++; break;
                case 'B': countB++; break;
                case 'C': countC++; break;
                case 'D': countD++; break;
                case 'F': countF++; break;
                default: break;
            }
        }

        int n = (int)records.size();
        float avgTotal = sumTotal / n;
        float avgPercent = sumPercent / n;

        cout << fixed << setprecision(2);
        cout << "Number of students       : " << n << "\n";
        cout << "Average total marks      : " << avgTotal << " / " << MAX_TOTAL << "\n";
        cout << "Average percentage       : " << avgPercent << "%\n\n";

        cout << "Topper (Highest Total):\n";
        displayStudentDetails(*highest);

        cout << "Lowest Scorer:\n";
        displayStudentDetails(*lowest);

        cout << "\nGrade Distribution (Histogram):\n";

        auto printBar = [](char grade, int count) {
            cout << "Grade " << grade << " : " << setw(3) << count << " | ";
            for (int i = 0; i < count; ++i) cout << '*';
            cout << "\n";
        };

        printBar('A', countA);
        printBar('B', countB);
        printBar('C', countC);
        printBar('D', countD);
        printBar('F', countF);

        cout << "=============================================\n";
    }
};

// MENUS

void adminMenu(StudentSystem &sys) {
    while (true) {
        cout << "\n========== ADMIN MENU ==========\n";
        cout << "1. Add New Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by Roll\n";
        cout << "4. Update Student Marks\n";
        cout << "5. Delete Student Record\n";
        cout << "6. View Reports & Statistics\n";
        cout << "7. Logout\n";
        cout << "Enter your choice (1-7): ";

        int ch;
        cin >> ch;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 7.\n";
            continue;
        }

        switch (ch) {
            case 1: sys.addStudent();        break;
            case 2: sys.displayAllStudents(); break;
            case 3: sys.searchStudent();     break;
            case 4: sys.updateStudent();     break;
            case 5: sys.deleteStudent();     break;
            case 6: sys.showReports();       break;
            case 7: 
                cout << "Logging out from ADMIN account...\n";
                return;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 7.\n";
        }
    }
}

void staffMenu(StudentSystem &sys) {
    while (true) {
        cout << "\n========== STAFF MENU ==========\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student by Roll\n";
        cout << "3. View Reports & Statistics\n";
        cout << "4. Logout\n";
        cout << "Enter your choice (1-4): ";

        int ch;
        cin >> ch;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;
        }

        switch (ch) {
            case 1: sys.displayAllStudents(); break;
            case 2: sys.searchStudent();      break;
            case 3: sys.showReports();        break;
            case 4:
                cout << "Logging out from STAFF account...\n";
                return;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 4.\n";
        }
    }
}

void guestMenu(StudentSystem &sys) {
    while (true) {
        cout << "\n========== GUEST MENU ==========\n";
        cout << "1. Display All Students\n";
        cout << "2. Logout\n";
        cout << "Enter your choice (1-2): ";

        int ch;
        cin >> ch;

        if (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter 1 or 2.\n";
            continue;
        }

        switch (ch) {
            case 1: sys.displayAllStudents(); break;
            case 2:
                cout << "Logging out from GUEST account...\n";
                return;
            default:
                cout << "Invalid choice. Please enter 1 or 2.\n";
        }
    }
}

int main() {
    UserSession session;

    if (!session.login()) {
        return 0;
    }

    StudentSystem sys;

    if (session.role == "ADMIN") {
        adminMenu(sys);
    } else if (session.role == "STAFF") {
        staffMenu(sys);
    } else {
        guestMenu(sys);
    }

    cout << "\nThank you for using the Student Marks Management System.\n";
    return 0;
}