
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <filesystem>

namespace fs = std::filesystem;

// Student Class
class Student {
public:
    std::string name;
    std::string indexNumber;

    Student(std::string name = "", std::string indexNumber = "") : name(name), indexNumber(indexNumber) {}

    void display() const {
        std::cout << "Name: " << name << ", Index Number: " << indexNumber << std::endl;
    }

    // Save student data to an output stream
    void save(std::ofstream& ofs) const {
        ofs << name << "\n";
        ofs << indexNumber << "\n";
    }

    // Load student data from an input stream
    static Student load(std::ifstream& ifs) {
        std::string name;
        std::string indexNumber;
        std::getline(ifs, name);
        std::getline(ifs, indexNumber);
        return Student(name, indexNumber);
    }
};

// Attendance Status Enum
enum class AttendanceStatus {
    Present,
    Absent,
    Late
};

// Convert AttendanceStatus to string
std::string attendanceStatusToString(AttendanceStatus status) {
    switch (status) {
        case AttendanceStatus::Present: return "Present";
        case AttendanceStatus::Absent:  return "Absent";
        case AttendanceStatus::Late:    return "Late";
        default:                        return "Unknown";
    }
}

// Convert string to AttendanceStatus
AttendanceStatus stringToAttendanceStatus(const std::string& statusStr) {
    if (statusStr == "Present") return AttendanceStatus::Present;
    if (statusStr == "Absent")  return AttendanceStatus::Absent;
    if (statusStr == "Late")    return AttendanceStatus::Late;
    return AttendanceStatus::Absent; // Default or error case
}

// Attendance Record Struct
struct AttendanceRecord {
    std::string studentIndexNumber;
    AttendanceStatus status;

    void save(std::ofstream& ofs) const {
        ofs << studentIndexNumber << "\n";
        ofs << attendanceStatusToString(status) << "\n";
    }

    static AttendanceRecord load(std::ifstream& ifs) {
        AttendanceRecord record;
        std::string statusStr;
        std::getline(ifs, record.studentIndexNumber);
        std::getline(ifs, statusStr);
        record.status = stringToAttendanceStatus(statusStr);
        return record;
    }
};

// Attendance Session Class
class AttendanceSession {
public:
    std::string courseCode;
    std::string date;
    std::string startTime;
    int duration;
    std::vector<AttendanceRecord> records;

    AttendanceSession(std::string courseCode = "", std::string date = "", std::string startTime = "", int duration = 0)
        : courseCode(courseCode), date(date), startTime(startTime), duration(duration) {}

    void display() const {
        std::cout << "Course: " << courseCode << ", Date: " << date 
                  << ", Start Time: " << startTime << ", Duration: " << duration << " hours\n";
    }

    // Generate filename for session
    std::string getFilename() const {
        return "session_" + courseCode + "_" + date + ".txt";
    }

    // Save session data to file
    void saveToFile() const {
        std::ofstream ofs(getFilename());
        if (!ofs.is_open()) {
            std::cerr << "Error: Could not open file " << getFilename() << " for writing.\n";
            return;
        }
        ofs << courseCode << "\n";
        ofs << date << "\n";
        ofs << startTime << "\n";
        ofs << duration << "\n";
        ofs << records.size() << "\n"; // Number of records
        for (const auto& record : records) {
            record.save(ofs);
        }
        ofs.close();
        std::cout << "Attendance session saved to " << getFilename() << "\n";
    }

    // Load session data from file
    static AttendanceSession loadFromFile(const std::string& filename) {
        std::ifstream ifs(filename);
        if (!ifs.is_open()) {
            std::cerr << "Error: Could not open file " << filename << " for reading.\n";
            return AttendanceSession("", "", "", 0); // Return an invalid session
        }
        std::string courseCode, date, startTime, durationStr;
        std::getline(ifs, courseCode);
        std::getline(ifs, date);
        std::getline(ifs, startTime);
        std::getline(ifs, durationStr);
        int duration = std::stoi(durationStr);

        AttendanceSession session(courseCode, date, startTime, duration);

        std::string numRecordsStr;
        std::getline(ifs, numRecordsStr);
        int numRecords = std::stoi(numRecordsStr);
        for (int i = 0; i < numRecords; ++i) {
            session.records.push_back(AttendanceRecord::load(ifs));
        }
        ifs.close();
        std::cout << "Attendance session loaded from " << filename << "\n";
        return session;
    }
};

// Function to add a new student
void addStudent(std::vector<Student>& students) {
    std::string name, indexNumber;
    std::cout << "Enter student name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer
    std::getline(std::cin, name);
    std::cout << "Enter student index number: ";
    std::getline(std::cin, indexNumber);
    students.emplace_back(name, indexNumber);
    std::cout << "Student added successfully!\n";
}

// Function to view all registered students
void viewStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students registered yet.\n";
        return;
    }
    std::cout << "\n--- Registered Students ---\n";
    for (const auto& student : students) {
        student.display();
    }
    std::cout << "---------------------------\n";
}

// Function to search for a student by index number
void searchStudent(const std::vector<Student>& students) {
    std::string indexNumber;
    std::cout << "Enter index number to search: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer
    std::getline(std::cin, indexNumber);

    bool found = false;
    for (const auto& student : students) {
        if (student.indexNumber == indexNumber) {
            std::cout << "\nStudent Found:\n";
            student.display();
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "Student with index number " << indexNumber << " not found.\n";
    }
}

// Function to save students to file
void saveStudentsToFile(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }
    for (const auto& student : students) {
        student.save(ofs);
    }
    ofs.close();
    std::cout << "Student data saved to " << filename << "\n";
}

// Function to load students from file
void loadStudentsFromFile(std::vector<Student>& students, const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open file " << filename << " for reading. Starting with empty student list.\n";
        return;
    }
    students.clear(); // Clear existing students before loading
    while (ifs.peek() != EOF) { // Check for end of file
        students.push_back(Student::load(ifs));
    }
    ifs.close();
    std::cout << "Student data loaded from " << filename << "\n";
}

// Function to create a new lecture session
AttendanceSession createLectureSession() {
    std::string courseCode, date, startTime, durationStr;
    int duration;

    std::cout << "Enter course code: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, courseCode);

    std::cout << "Enter date (YYYY-MM-DD): ";
    std::getline(std::cin, date);

    std::cout << "Enter start time (HH:MM): ";
    std::getline(std::cin, startTime);

    std::cout << "Enter duration in hours: ";
    std::cin >> duration;

    return AttendanceSession(courseCode, date, startTime, duration);
}

// Function to mark attendance for a session
void markAttendance(AttendanceSession& session, const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students registered to mark attendance.\n";
        return;
    }

    std::cout << "\n--- Mark Attendance for Session: ";
    session.display();
    std::cout << "---------------------------\n";

    session.records.clear(); // Clear previous records if any

    for (const auto& student : students) {
        std::cout << "Mark attendance for " << student.name << " (" << student.indexNumber << ") [P/A/L]: ";
        char statusChar;
        std::cin >> statusChar;
        AttendanceStatus status;
        switch (toupper(statusChar)) {
            case 'P': status = AttendanceStatus::Present; break;
            case 'A': status = AttendanceStatus::Absent;  break;
            case 'L': status = AttendanceStatus::Late;    break;
            default:  status = AttendanceStatus::Absent; 
                      std::cout << "Invalid input, marking as Absent.\n"; break;
        }
        session.records.push_back({student.indexNumber, status});
    }
    std::cout << "Attendance marked successfully!\n";
}

// Function to update attendance records
void updateAttendance(AttendanceSession& session, const std::vector<Student>& students) {
    if (session.records.empty()) {
        std::cout << "No attendance records to update for this session.\n";
        return;
    }

    std::cout << "\n--- Update Attendance for Session: ";
    session.display();
    std::cout << "---------------------------\n";

    std::string indexToUpdate;
    std::cout << "Enter student index number to update attendance: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, indexToUpdate);

    bool found = false;
    for (auto& record : session.records) {
        if (record.studentIndexNumber == indexToUpdate) {
            std::cout << "Current status for " << indexToUpdate << ": " << attendanceStatusToString(record.status) << "\n";
            std::cout << "Enter new status [P/A/L]: ";
            char statusChar;
            std::cin >> statusChar;
            switch (toupper(statusChar)) {
                case 'P': record.status = AttendanceStatus::Present; break;
                case 'A': record.status = AttendanceStatus::Absent;  break;
                case 'L': record.status = AttendanceStatus::Late;    break;
                default:  std::cout << "Invalid input, status not changed.\n"; break;
            }
            std::cout << "Attendance updated successfully!\n";
            found = true;
            break;
        }
    }
    if (!found) {
        std::cout << "Student with index number " << indexToUpdate << " not found in this session's records.\n";
    }
}

// Function to display attendance list for a session
void displayAttendanceList(const AttendanceSession& session, const std::vector<Student>& students) {
    if (session.records.empty()) {
        std::cout << "No attendance records for this session.\n";
        return;
    }

    std::cout << "\n--- Attendance List for Session: ";
    session.display();
    std::cout << "---------------------------\n";

    for (const auto& record : session.records) {
        std::string studentName = "Unknown";
        for (const auto& student : students) {
            if (student.indexNumber == record.studentIndexNumber) {
                studentName = student.name;
                break;
            }
        }
        std::cout << "Student: " << studentName << " (" << record.studentIndexNumber 
                  << ") - Status: " << attendanceStatusToString(record.status) << "\n";
    }
    std::cout << "---------------------------\n";
}

// Function to display summary counts of attendance status
void displayAttendanceSummary(const AttendanceSession& session) {
    if (session.records.empty()) {
        std::cout << "No attendance records for this session to summarize.\n";
        return;
    }

    int presentCount = 0;
    int absentCount = 0;
    int lateCount = 0;

    for (const auto& record : session.records) {
        switch (record.status) {
            case AttendanceStatus::Present: presentCount++; break;
            case AttendanceStatus::Absent:  absentCount++;  break;
            case AttendanceStatus::Late:    lateCount++;    break;
        }
    }

    std::cout << "\n--- Attendance Summary for Session: ";
    session.display();
    std::cout << "---------------------------\n";
    std::cout << "Present: " << presentCount << "\n";
    std::cout << "Absent:  " << absentCount << "\n";
    std::cout << "Late:    " << lateCount << "\n";
    std::cout << "---------------------------\n";
}

// Student management menu
void displayStudentMenu() {
    std::cout << "\n--- Student Management ---\n";
    std::cout << "1. Add New Student\n";
    std::cout << "2. View All Students\n";
    std::cout << "3. Search Student by Index Number\n";
    std::cout << "4. Back to Main Menu\n";
    std::cout << "Enter your choice: ";
}

// Attendance session management menu
void displaySessionMenu() {
    std::cout << "\n--- Attendance Session Management ---\n";
    std::cout << "1. Create New Session\n";
    std::cout << "2. Mark Attendance\n";
    std::cout << "3. Update Attendance\n";
    std::cout << "4. View Attendance List\n";
    std::cout << "5. View Attendance Summary\n";
    std::cout << "6. Back to Main Menu\n";
    std::cout << "Enter your choice: ";
}

// Main menu function
void displayMainMenu() {
    std::cout << "\n--- Main Menu ---\n";
    std::cout << "1. Student Management\n";
    std::cout << "2. Attendance Session Management\n";
    std::cout << "3. Reports and Summary\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {
    std::vector<Student> students;
    const std::string studentFilename = "students.txt";
    AttendanceSession currentSession("", "", "", 0); // To hold the active session

    loadStudentsFromFile(students, studentFilename);

    // Attempt to load the most recent session file
    std::string latestSessionFile = "";
    fs::path currentPath = fs::current_path();
    for (const auto& entry : fs::directory_iterator(currentPath)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            std::string filename = entry.path().filename().string();
            if (filename.rfind("session_", 0) == 0) { // Starts with "session_"
                if (latestSessionFile == "" || filename > latestSessionFile) { // Simple string comparison for latest date
                    latestSessionFile = filename;
                }
            }
        }
    }

    if (!latestSessionFile.empty()) {
        currentSession = AttendanceSession::loadFromFile(latestSessionFile);
    } else {
        std::cout << "No previous session found. Please create a new session.\n";
    }

    int choice;
    do {
        displayMainMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: { // Student Management
                int studentChoice;
                do {
                    displayStudentMenu();
                    std::cin >> studentChoice;
                    switch (studentChoice) {
                        case 1:
                            addStudent(students);
                            saveStudentsToFile(students, studentFilename);
                            break;
                        case 2:
                            viewStudents(students);
                            break;
                        case 3:
                            searchStudent(students);
                            break;
                        case 4:
                            std::cout << "Returning to Main Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                    }
                } while (studentChoice != 4);
                break;
            }
            case 2: { // Attendance Session Management
                int sessionChoice;
                do {
                    displaySessionMenu();
                    std::cin >> sessionChoice;
                    switch (sessionChoice) {
                        case 1: { // Create New Session
                            currentSession = createLectureSession();
                            currentSession.saveToFile();
                            break;
                        }
                        case 2: { // Mark Attendance
                            if (currentSession.courseCode.empty()) {
                                std::cout << "Please create or load a session first.\n";
                            } else {
                                markAttendance(currentSession, students);
                                currentSession.saveToFile();
                            }
                            break;
                        }
                        case 3: { // Update Attendance
                            if (currentSession.courseCode.empty()) {
                                std::cout << "Please create or load a session first.\n";
                            }
                             else {
                                updateAttendance(currentSession, students);
                                currentSession.saveToFile();
                            }
                            break;
                        }
                        case 4: { // View Attendance List
                            if (currentSession.courseCode.empty()) {
                                std::cout << "Please create or load a session first.\n";
                            } else {
                                displayAttendanceList(currentSession, students);
                            }
                            break;
                        }
                        case 5: { // View Attendance Summary
                            if (currentSession.courseCode.empty()) {
                                std::cout << "Please create or load a session first.\n";
                            }
                             else {
                                displayAttendanceSummary(currentSession);
                            }
                            break;
                        }
                        case 6:
                            std::cout << "Returning to Main Menu.\n";
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                    }
                } while (sessionChoice != 6);
                break;
            }
            case 3: { // Reports and Summary (Integrate existing display functions)
                if (currentSession.courseCode.empty()) {
                    std::cout << "Please create or load a session first to view reports.\n";
                } else {
                    displayAttendanceList(currentSession, students);
                    displayAttendanceSummary(currentSession);
                }
                break;
            }
            case 4:
                std::cout << "Exiting program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
