#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Student {
    string firstName;
    string lastName;
    int rollNumber;
    float CGPA;
    string courses;
    
    void display() const {
        cout << "\nFirst Name: " << firstName
             << "\nLast Name: " << lastName
             << "\nRoll Number: " << rollNumber
             << "\nCGPA: " << CGPA
             << "\nCourses: " << courses << "\n";
    }
};
class StudentManager {
    vector<Student> students;
    
    int findByRoll(int roll) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].rollNumber == roll)
                return i;
        }
        return -1;
    }
public:
    // -------------------- ADMIN LOGIN FROM FILE --------------------
    bool login() {
        ifstream file("admin.txt");
        if (!file) {
            cout << "Error: admin.txt not found.\n";
            return false;
        }

        string storedID, storedPass;
        getline(file, storedID);
        getline(file, storedPass);
        file.close();

        string id, pass;
        cout << "\n--- Admin Login ---\n";
        cout << "ID: ";
        cin >> id;
        cout << "Password: ";
        cin >> pass;

        if (id == storedID && pass == storedPass) {
            cout << "Login successful!\n";
            return true;
        }

        cout << "Invalid ID or password!\n";
        return false;
    }
    // ---------------------------------------------------------------
    void addStudent() {
        Student s;
        cout << "\nFirst name: ";
        cin >> s.firstName;
        cout << "Last name: ";
        cin >> s.lastName;
        cout << "Roll number: ";
        cin >> s.rollNumber;
        
        if (findByRoll(s.rollNumber) != -1) {
            cout << "Roll number already exists!\n";
            return;
        }
        
        cout << "CGPA: ";
        cin >> s.CGPA;
        cin.ignore();
        cout << "Courses (space-separated): ";
        getline(cin, s.courses);
        
        students.push_back(s);
        cout << "Student added successfully!\n";
    }
    
    void searchByRoll() {
        int roll;
        cout << "Enter roll number: ";
        cin >> roll;
        
        int idx = findByRoll(roll);
        if (idx == -1) {
            cout << "Student not found!\n";
            return;
        }
        students[idx].display();
    }
    
    void searchByName() {
        string name;
        cout << "Enter first name: ";
        cin >> name;
        
        bool found = false;
        for (const auto& s : students) {
            if (s.firstName == name) {
                s.display();
                found = true;
            }
        }
        if (!found) cout << "No student found!\n";
    }
    
    void deleteStudent() {
        int roll;
        cout << "Enter roll number: ";
        cin >> roll;
        
        int idx = findByRoll(roll);
        if (idx == -1) {
            cout << "Student not found!\n";
            return;
        }
        
        students.erase(students.begin() + idx);
        cout << "Student deleted!\n";
    }
    
    void updateStudent() {
        int roll;
        cout << "Enter roll number: ";
        cin >> roll;
        cin.ignore();

        int idx = findByRoll(roll);
        if (idx == -1) {
            cout << "Student not found!\n";
            return;
        }

        int choice;
        cout << "Update: 1-First Name 2-Last Name 3-CGPA 4-Courses\nChoice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "New First Name: ";
            getline(cin, students[idx].firstName);
        } else if (choice == 2) {
            cout << "New Last Name: ";
            getline(cin, students[idx].lastName);
        } else if (choice == 3) {
            cout << "New CGPA: ";
            cin >> students[idx].CGPA;
        } else if (choice == 4) {
            cout << "New Courses: ";
            getline(cin, students[idx].courses);
        } else {
            cout << "Invalid choice.\n";
            return;
        }

        cout << "Updated successfully!\n";
    } 

    
    void displayAll() {
        if (students.empty()) {
            cout << "No students in database.\n";
            return;
        }
        cout << "\nTotal Students: " << students.size() << "\n";
        for (const auto& s : students) {
            s.display();
        }
    }
    
    void saveToFile() {
        ofstream file("students.csv");
        if (!file) {
            cout << "Error saving file!\n";
            return;
        }
        
        file << "FirstName,LastName,RollNumber,CGPA,Courses\n";
        
        for (const auto& s : students) {
            file << s.firstName << ","
                 << s.lastName << ","
                 << s.rollNumber << ","
                 << s.CGPA << ","
                 << s.courses << "\n";
        }
        
        file.close();
        cout << "Data saved to students.csv!\n";
    }
    
    void loadFromFile() {
        ifstream file("students.csv");
        if (!file) return;
        
        students.clear();
        string line;
        
        getline(file, line);
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            Student s;
            string rollStr, cgpaStr;
            
            getline(ss, s.firstName, ',');
            getline(ss, s.lastName, ',');
            getline(ss, rollStr, ',');
            getline(ss, cgpaStr, ',');
            getline(ss, s.courses);
            
            try {
                s.rollNumber = stoi(rollStr);
                s.CGPA = stof(cgpaStr);
                students.push_back(s);
            } catch (...) {
                continue;
            }
        }
        
        file.close();
        if (!students.empty())
            cout << "Loaded " << students.size() << " students from students.csv\n";
    }
};

int main() {
    StudentManager mgr;
    mgr.loadFromFile();

    // ---------------- ADMIN LOGIN CHECK ----------------
    if (!mgr.login()) {
        cout << "Access denied. Exiting...\n";
        return 0;
    }
    // ----------------------------------------------------

    while (true) {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Search by Roll Number\n";
        cout << "3. Search by Name\n";
        cout << "4. Display All Students\n";
        cout << "5. Delete Student\n";
        cout << "6. Update Student\n";
        cout << "7. Exit\n";
        cout << "Choice: ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1: mgr.addStudent(); break;
            case 2: mgr.searchByRoll(); break;
            case 3: mgr.searchByName(); break;
            case 4: mgr.displayAll(); break;
            case 5: mgr.deleteStudent(); break;
            case 6: mgr.updateStudent(); break;
            case 7:
                mgr.saveToFile();
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
