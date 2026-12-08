/* 
    Project Members: Jenish BHandari, Pallav Bhattarai, Unish Rizal
    Course: BCA-IT { 2nd Semester }
    Project: Comprehensive Student Management & Attendance System
    College: College of Information Technology and Engineering
*/

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

// ==========================================
// CLASS DEFINITION & ENCAPSULATION MODULE
// ==========================================
class Student {
private:
    // Private data members (Encapsulation: protecting data from direct outside modification)
    int id, attendedDays, totalDays;
    string name;
    float marks;

    // Helper method to automatically compute letter grades based on marks
    inline char calculateGrade() const {
        if (marks >= 90) return 'A';
        else if (marks >= 80) return 'B';
        else if (marks >= 70) return 'C';
        else if (marks >= 60) return 'D';
        else return 'F';
    }

public:
    // Default and Parameterized Constructor
    Student(int studentId = 0, string n = "", float m = 0.0f, int att = 0, int tot = 0) 
        : id(studentId), name(n), marks(m), attendedDays(att), totalDays(tot) {}

    // Copy Constructor
    Student(const Student& other) {
        id = other.id;
        name = other.name;
        marks = other.marks;
        attendedDays = other.attendedDays;
        totalDays = other.totalDays;
    }

    // Destructor
    ~Student() {}

    // Getter methods (Accessors) to safely retrieve private data
    int getId() const { return id; }
    string getName() const { return name; }
    float getMarks() const { return marks; }
    int getAttendedDays() const { return attendedDays; }
    int getTotalDays() const { return totalDays; }

    // Setter methods (Mutators) with exception handling for data validation
    void setId(int studentId) { 
        if (studentId <= 0) throw invalid_argument("ID must be positive.");
        id = studentId; 
    }
    
    void setName(const string& n) { 
        if (n.empty()) throw invalid_argument("Name cannot be blank.");
        if (n.find('|') != string::npos) throw invalid_argument("Name cannot contain the '|' character.");
        name = n; 
    }
    
    void setMarks(float m) {
        if (m < 0 || m > 100) throw out_of_range("Marks out of bounds (0-100).");
        marks = m;
    }
    
    void setAttendance(int att, int tot) {
        if (tot < 0 || att < 0 || att > tot) throw invalid_argument("Invalid attendance values.");
        attendedDays = att;
        totalDays = tot;
    }

    // Function to record daily attendance status
    void recordAttendance(bool present) {
        totalDays++;
        if (present) {
            attendedDays++;
        }
    }

    // Display basic student row in tabular format
    void display() const {
        float pct = (totalDays > 0) ? ((float)attendedDays / totalDays) * 100 : 0;
        cout << left << setw(8) << id
             << setw(20) << name 
             << setw(10) << fixed << setprecision(2) << marks 
             << setw(8) << calculateGrade()
             << attendedDays << "/" << totalDays << " (" << fixed << setprecision(1) << pct << "%)\n";
    }

    // Display detailed student profile
    void displayDetailed() const {
        float pct = (totalDays > 0) ? ((float)attendedDays / totalDays) * 100 : 0;
        cout << "\nStudent Found:\n";
        cout << "ID: " << id << "\n";
        cout << "Name: " << name << "\n";
        cout << "Marks: " << fixed << setprecision(2) << marks << "\n";
        cout << "Grade: " << calculateGrade() << "\n";
        cout << "Attendance: " << attendedDays << "/" << totalDays << " (" << fixed << setprecision(1) << pct << "%)\n";
    }
};

// Friend-like helper function for printing a quick ID/Name summary badge
void printSummaryBadge(const Student& s) {
    cout << "[BADGE] ID: " << s.getId() << " | Name: " << s.getName() << endl;
}

// Global data structures for in-memory storage and file persistence
vector<Student> students;
const string FILENAME = "students.txt";

// ==========================================
// SEARCH ALGORITHM MODULE
// ==========================================
// Linear search function using a standard iterator loop to find a student by ID
vector<Student>::iterator findStudent(int id) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->getId() == id) {
            return it;
        }
    }
    return students.end(); // Returns end iterator if not found
}

// ==========================================
// ROBUST INPUT VALIDATION MODULE
// ==========================================
// Handles bad integer inputs to prevent infinite loops
int getValidInt(const string& prompt, int minVal = numeric_limits<int>::min(), int maxVal = numeric_limits<int>::max()) {
    int val;
    cout << prompt;
    while (!(cin >> val) || val < minVal || val > maxVal) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again: ";
    }
    return val;
}

// Ensures full names are not empty and do not contain restricted delimiters
string getValidName(const string& prompt) {
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << prompt;
    getline(cin, name);
    while (name.find_first_not_of(' ') == string::npos || name.find('|') != string::npos) {
        if (name.find('|') != string::npos) {
            cout << "Name cannot contain the '|' character. " << prompt;
        } else {
            cout << "Name cannot be empty. " << prompt;
        }
        getline(cin, name);
    }
    return name;
}

// ==========================================
// FILE HANDLING MODULE (Persistence)
// ==========================================
// Appends a single newly added student record to the text file
void appendToFile(const Student& s) {
    ofstream outFile(FILENAME, ios::app);
    if (!outFile) {
        cout << "Error: Could not open file for writing.\n";
        return;
    }
    outFile << s.getId() << "|" << s.getName() << "|" << s.getMarks() << "|" << s.getAttendedDays() << "|" << s.getTotalDays() << "\n";
    outFile.close();
}

// Overwrites and saves the entire vector list to the file (used after updates/deletions)
void saveToFile() {
    ofstream outFile(FILENAME);
    if (!outFile) {
        cout << "Error: Could not open file for writing.\n";
        return;
    }
    for (const auto& s : students) {
        outFile << s.getId() << "|" << s.getName() << "|" << s.getMarks() << "|" << s.getAttendedDays() << "|" << s.getTotalDays() << "\n";
    }
    outFile.close();
}

// Reads saved text data line by line and populates the vector upon program startup
void loadFromFile() {
    ifstream inFile(FILENAME);
    if (!inFile) return; // Exit if file doesn't exist yet

    students.clear();
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string idStr, name, marksStr, attStr, totStr;

        // Parse pipe-delimited values
        if (getline(ss, idStr, '|') &&
            getline(ss, name, '|') &&
            getline(ss, marksStr, '|') &&
            getline(ss, attStr, '|') &&
            getline(ss, totStr, '|')) {
            
            try {
                int id = stoi(idStr);
                float marks = stof(marksStr);
                int att = stoi(attStr);
                int tot = stoi(totStr);
                students.emplace_back(id, name, marks, att, tot);
            } catch (...) {
                continue; // Skip corrupted lines safely
            }
        }
    }
    inFile.close();
}

// ==========================================
// CORE BUSINESS LOGIC MODULE (CRUD Operations)
// ==========================================

// 1. Add new student record
void addRecord() {
    string name = getValidName("Enter Full Name: ");
    int id = getValidInt("Enter Unique ID for " + name + ": ", 1);

    // Check for ID duplication
    if (findStudent(id) != students.end()) {
        cout << "Error: Student ID already exists! Each student needs a unique ID.\n";
        return;
    }

    float marks;
    cout << "Enter Marks: ";
    while (!(cin >> marks) || marks < 0 || marks > 100) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid marks. Please enter a value between 0 and 100: ";
    }

    try {
        Student newStudent(id, name, marks, 0, 0);
        students.push_back(newStudent);
        appendToFile(newStudent);
        cout << "[NOTICE]: Record added successfully!\n";
    } catch (const exception& e) {
        cout << "Error caught: " << e.what() << "\n";
    }
}

// 2. Update existing student record
void updateRecord() {
    if (students.empty()) {
        cout << "\nNo records found to update.\n";
        return;
    }

    int targetId = getValidInt("\nEnter ID of the student to update: ");
    auto it = findStudent(targetId);

    if (it == students.end()) {
        cout << "Student ID not found.\n";
        return;
    }

    cout << "\nCurrent details:\n";
    it->displayDetailed();

    int choice = getValidInt("\nWhat would you like to update?\n1. ID\n2. Name\n3. Marks\n4. Attendance\n5. All\nChoice: ", 1, 5);

    try {
        if (choice == 1 || choice == 5) {
            int newId = getValidInt("Enter new Unique ID: ", 1);
            auto checkId = findStudent(newId);
            if (checkId != students.end() && checkId != it) {
                cout << "Error: ID already exists for another student. Update skipped.\n";
                return;
            }
            it->setId(newId);
        }

        if (choice == 2 || choice == 5) {
            it->setName(getValidName("Enter new Full Name: "));
        }

        if (choice == 3 || choice == 5) {
            float newMarks;
            cout << "Enter new Marks: ";
            while (!(cin >> newMarks) || newMarks < 0 || newMarks > 100) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid marks. Enter a value between 0 and 100: ";
            }
            it->setMarks(newMarks);
        }

        if (choice == 4 || choice == 5) {
            int tot = getValidInt("Enter Total Days: ", 0);
            int att = getValidInt("Enter Attended Days: ", 0, tot);
            it->setAttendance(att, tot);
        }

        saveToFile();
        cout << "Record updated successfully!\n";
    } catch (const exception& e) {
        cout << "Update Exception: " << e.what() << "\n";
    }
}

// 3. View all student records in table format
void displayRecords() {
    if (students.empty()) {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\n" << left << setw(8) << "ID" << setw(20) << "Name" << setw(10) << "Marks" << setw(8) << "Grade" << "Attendance" << "\n";
    cout << "------------------------------------------------------------------------------------------\n";

    for (const auto& s : students) {
        s.display();
    }
}

// 4. Search specific student by ID
void searchRecord() {
    if (students.empty()) {
        cout << "\nNo records found.\n";
        return;
    }
    
    int targetId = getValidInt("\nEnter ID to search: ");
    auto it = findStudent(targetId);

    if (it != students.end()) {
        it->displayDetailed();
        printSummaryBadge(*it);
    } else {
        cout << "\nStudent with ID " << targetId << " not found.\n";
    }
}

// 5. Mark daily attendance for all students
void markAttendance() {
    if (students.empty()) {
        cout << "\nNo students found.\n";
        return;
    }
    
    cout << "\nEnter 1 for Present, 0 for Absent:\n";
    for (auto& s : students) {
        int status = getValidInt(s.getName() + " (ID: " + to_string(s.getId()) + "): ", 0, 1);
        s.recordAttendance(status == 1);
    }
    saveToFile();
    cout << "Attendance updated.\n";
}

// 6. Delete student record by ID
void deleteRecord() {
    if (students.empty()) {
        cout << "\nNo records found.\n";
        return;
    }
    
    int targetId = getValidInt("Enter ID of the student to delete record: ");
    auto it = findStudent(targetId);
    
    if (it != students.end()) {
        cout << "Deleting student: " << it->getName() << " (ID: " << it->getId() << ")\n";
        students.erase(it); // Safely removes element from vector
        saveToFile();       // Sync changes to text file
        cout << "Deleted successfully!\n";
    } else {
        cout << "Student ID not found.\n";
    }
}

// ==========================================
// MAIN CONTROL LOOP MODULE
// ==========================================
int main() {
    // Step 1: Load previous data from text file upon startup
    loadFromFile();

    // Step 2: Main application menu loop
    while (true) {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n"
             << "2. Update Student\n"
             << "3. View Students\n"
             << "4. Search Student\n"
             << "5. Mark Attendance\n"
             << "6. Delete Student\n"
             << "7. Exit\n";
             
        int choice = getValidInt("Choice: ", 1, 7);

        // Step 3: Handle exit option safely
        if (choice == 7) {
            saveToFile();
            cout << "Thank you for using Student Management System. Records saved to " << FILENAME << ".\n";
            break;
        }

        // Step 4: Route menu choice to corresponding functions via switch-case
        switch(choice) {
            case 1: addRecord(); break;
            case 2: updateRecord(); break;
            case 3: displayRecords(); break;
            case 4: searchRecord(); break;
            case 5: markAttendance(); break;
            case 6: deleteRecord(); break;
        }
    }
    return 0; // Program terminated successfully
}