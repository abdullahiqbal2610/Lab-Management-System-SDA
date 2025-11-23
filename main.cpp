#include "LabsManagement.h"

// Initialize static singleton instance to nullptr
FileManager* FileManager::instance = nullptr;

// WeekScheduleReport Implementation - Strategy Pattern
// I'm generating a complete weekly schedule showing all labs with full details
// This includes instructors, TAs, venues, and timing information for the entire week
void WeekScheduleReport::generate() const {
    cout << "\n";
    cout << "========================================================\n";
    cout << "     COMPLETE LAB SCHEDULE FOR ENTIRE WEEK\n";
    cout << "     FAST University Lahore\n";
    cout << "========================================================\n\n";
    
    // I define the days of the week we need to schedule
    const char* days[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
    
    // For each day, I'll show all the scheduled labs
    for(int d = 0; d < 5; d++) {
        cout << "\n=== " << days[d] << " ===\n";
        cout << string(60, '-') << endl;
        
        bool foundLabs = false;
        
        // I search through all labs to find those scheduled for this day
        for(const auto& lab : *labs) {
            if(strcmp(lab.getSchedule().getDay(), days[d]) == 0) {
                foundLabs = true;
                cout << "\n";
                
                // I display the basic lab information first
                cout << "Lab: " << lab.getLabName() << " (Section " << lab.getSection() << ")";
                if(lab.getIsMakeup()) {
                    cout << " [MAKEUP LAB]";
                }
                cout << endl;
                cout << "Time: " << lab.getSchedule().getStartTime() << " - " 
                     << lab.getSchedule().getEndTime() << endl;
                cout << "Venue: "; lab.getVenue().display(); cout << endl;
                
                // I need to find and show which instructor is teaching this lab
                for(const auto& instr : *instructors) {
                    if(instr.getId() == lab.getInstructorId()) {
                        cout << "Instructor: " << instr.getName() << endl;
                        break;
                    }
                }
                
                // Now I list all the TAs assigned to this lab
                cout << "TAs: ";
                for(int i = 0; i < lab.getTACount(); i++) {
                    for(const auto& ta : *tas) {
                        if(ta.getId() == lab.getTAId(i)) {
                            cout << ta.getName();
                            if(i < lab.getTACount() - 1) cout << ", ";
                            break;
                        }
                    }
                }
                cout << endl;
                cout << string(60, '-') << endl;
            }
        }
        
        // If I didn't find any labs for this day, I let the user know
        if(!foundLabs) {
            cout << "No labs scheduled for this day.\n";
        }
    }
    cout << "\n========================================================\n";
}

// WeekTimesheetReport Implementation - Strategy Pattern
// I generate a detailed timesheet report for a specific week
// This shows actual lab sessions conducted, their durations, and leave status
void WeekTimesheetReport::generate() const {
    cout << "\n";
    cout << "========================================================\n";
    cout << "     FILLED TIME SHEET FOR WEEK " << weekNumber << "\n";
    cout << "     FAST University Lahore\n";
    cout << "========================================================\n\n";
    
    // I go through each lab to generate their timesheet entries
    for(const auto& lab : *labs) {
        bool hasEntries = false;
        
        // I start with the lab's basic information
        cout << "\nLab: " << lab.getLabName() << " (Section " << lab.getSection() << ")\n";
        cout << "Venue: "; lab.getVenue().display(); cout << endl;
        cout << string(60, '-') << endl;
        
        // Now I show all the timesheet entries for this lab
        for(int i = 0; i < lab.getTimesheetCount(); i++) {
            const TimeSlot& ts = lab.getTimesheet(i);
            if(ts.getIsFilled()) {
                hasEntries = true;
                cout << "Day: " << ts.getDay() 
                     << " | Time: " << ts.getStartTime() << " - " << ts.getEndTime();
                
                // I check if this was a leave or an actual session
                if(ts.getIsLeave()) {
                    cout << " | Status: LEAVE";
                } else {
                    cout << " | Duration: " << fixed << setprecision(2) 
                         << ts.getDuration() << " hours";
                }
                cout << endl;
            }
        }
        
        // If I didn't find any entries, I inform the user
        if(!hasEntries) {
            cout << "No timesheet entries for this week.\n";
        }
        cout << string(60, '-') << endl;
    }
    cout << "\n========================================================\n";
}

// SemesterLabReport Implementation - Strategy Pattern
// I create a comprehensive semester report for a specific lab
// This shows all sessions, contact hours, leaves, and summary statistics
void SemesterLabReport::generate() const {
    // First, I check if the lab actually exists
    if(!lab) {
        cout << "Error: Lab not found!" << endl;
        return;
    }
    
    cout << "\n";
    cout << "========================================================\n";
    cout << "     SEMESTER REPORT FOR LAB\n";
    cout << "     FAST University Lahore\n";
    cout << "========================================================\n\n";
    
    // I display the basic lab information at the top
    cout << "Lab: " << lab->getLabName() << " (Section " << lab->getSection() << ")\n";
    cout << "Venue: "; lab->getVenue().display(); cout << "\n\n";
    
    // I need to find and show who the instructor is
    for(const auto& instr : *instructors) {
        if(instr.getId() == lab->getInstructorId()) {
            cout << "Instructor: " << instr.getName() << endl;
            break;
        }
    }
    
    // Now I list all the TAs working with this lab
    cout << "TAs: ";
    for(int i = 0; i < lab->getTACount(); i++) {
        for(const auto& ta : *tas) {
            if(ta.getId() == lab->getTAId(i)) {
                cout << ta.getName();
                if(i < lab->getTACount() - 1) cout << ", ";
                break;
            }
        }
    }
    cout << "\n\n";
    
    // Here I display all the sessions that were conducted
    cout << "=== ALL SESSIONS ===\n";
    cout << string(60, '-') << endl;
    
    int sessionNum = 1;
    for(int i = 0; i < lab->getTimesheetCount(); i++) {
        const TimeSlot& ts = lab->getTimesheet(i);
        if(ts.getIsFilled()) {
            cout << "Session " << sessionNum++ << ": ";
            cout << ts.getDay() << " | " << ts.getStartTime() << " - " << ts.getEndTime();
            
            // I indicate whether this was a leave or actual session
            if(ts.getIsLeave()) {
                cout << " | LEAVE";
            } else {
                cout << " | " << fixed << setprecision(2) << ts.getDuration() << " hrs";
            }
            cout << endl;
        }
    }
    
    // Finally, I provide a summary of the semester
    cout << "\n" << string(60, '-') << endl;
    cout << "\n=== SUMMARY ===\n";
    cout << "Total Contact Hours: " << fixed << setprecision(2) 
         << lab->getTotalContactHours() << " hours" << endl;
    cout << "Total Leaves: " << lab->getLeaveCount() << endl;
    cout << "Total Sessions Conducted: " << (lab->getTimesheetCount() - lab->getLeaveCount()) << endl;
    cout << "\n========================================================\n";
}

// Data Persistence Implementation using Singleton FileManager
// I'm using the Dependency Inversion Principle here
// I save and load all system data to/from binary files
void LabManagementSystem::saveData() {
    // I get the FileManager instance to access template methods
    FileManager* fm = FileManager::getInstance();
    
    // I save all our data vectors to their respective files
    fm->saveVector(instructors, INSTRUCTOR_FILE);
    fm->saveVector(tas, TA_FILE);
    fm->saveVector(labs, LAB_FILE);
    fm->saveVector(attendants, ATTENDANT_FILE);
    
    cout << "Data saved successfully to files." << endl;
}

void LabManagementSystem::loadData() {
    // I get the FileManager instance to load our data
    FileManager* fm = FileManager::getInstance();
    
    // I load all data from the saved files
    fm->loadVector(instructors, INSTRUCTOR_FILE);
    fm->loadVector(tas, TA_FILE);
    fm->loadVector(labs, LAB_FILE);
    fm->loadVector(attendants, ATTENDANT_FILE);
    
    cout << "Data loaded successfully from files." << endl;
}

// Academic Officer Operations Implementation
// I follow Single Responsibility Principle - each method does one specific task
// These methods let me add different types of personnel and labs to the system
void LabManagementSystem::addInstructor(const Instructor& instr) {
    instructors.push_back(instr);
    cout << "Instructor " << instr.getName() << " added successfully!" << endl;
}

void LabManagementSystem::addTA(const TA& ta) {
    tas.push_back(ta);
    cout << "TA " << ta.getName() << " added successfully!" << endl;
}

void LabManagementSystem::addLab(const Lab& lab) {
    labs.push_back(lab);
    cout << "Lab " << lab.getLabName() << " (Section " << lab.getSection() 
         << ") added successfully!" << endl;
}

void LabManagementSystem::addAttendant(const Attendant& att) {
    attendants.push_back(att);
    cout << "Attendant " << att.getName() << " added successfully!" << endl;
}

// Attendant Operations Implementation
// These methods help attendants fill timesheets and mark leaves
// I ensure data integrity and automatically save after operations
void LabManagementSystem::fillTimesheet(int labId, const TimeSlot& timesheet) {
    Lab* lab = findLab(labId);
    if(lab) {
        if(lab->addTimesheet(timesheet)) {
            cout << "Timesheet filled successfully for Lab ID: " << labId << endl;
            saveData();  // I auto-save after successful operation
        } else {
            cout << "Error: Maximum timesheets reached for this lab." << endl;
        }
    } else {
        cout << "Error: Lab not found!" << endl;
    }
}

// HOD Report Generation using Strategy Pattern
// I demonstrate Open/Closed Principle - it's easy to extend with new report types
// Each method creates and uses specific strategy for report generation
void LabManagementSystem::generateWeekSchedule() const {
    // Using Strategy Pattern for weekly schedule
    WeekScheduleReport report(&labs, &instructors, &tas);
    report.generate();
}

void LabManagementSystem::generateWeekTimesheet(int weekNum) const {
    // Using Strategy Pattern for weekly timesheet
    WeekTimesheetReport report(&labs, weekNum);
    report.generate();
}

void LabManagementSystem::generateLabSemesterReport(int labId) const {
    // Using Strategy Pattern for semester report
    const Lab* lab = findLab(labId);
    SemesterLabReport report(lab, &instructors, &tas);
    report.generate();
}

// Instructor Operations Implementation
// These methods let instructors request makeup labs
// I create new lab entries with makeup flag and save automatically
void LabManagementSystem::requestMakeupLab(int labId, const TimeSlot& makeupSchedule) {
    Lab* lab = findLab(labId);
    if(lab) {
        // I create a new makeup lab entry based on the existing lab
        Lab makeupLab = *lab;
        makeupLab.setSchedule(makeupSchedule);
        makeupLab.setIsMakeup(true);
        labs.push_back(makeupLab);
        
        // I find the instructor name to display who requested it
        const Instructor* instructor = findInstructor(lab->getInstructorId());
        string instructorName = "Unknown";
        if(instructor) {
            instructorName = instructor->getName();
        }
        
        // I show confirmation with all the details
        cout << "Makeup lab scheduled successfully!" << endl;
        cout << "Makeup lab details:\n";
        cout << "Lab: " << lab->getLabName() << " (Section " << lab->getSection() << ")" << endl;
        cout << "Instructor: " << instructorName << endl;
        cout << "Day: " << makeupSchedule.getDay() << endl;
        cout << "Time: " << makeupSchedule.getStartTime() << " - " 
             << makeupSchedule.getEndTime() << endl;
        
        saveData();  // I auto-save after successful operation
    } else {
        cout << "Error: Lab not found!" << endl;
    }
}

// Helper Functions Implementation (Search/Find operations)
// I use Low Coupling - return pointers to avoid unnecessary copying
// These provide efficient lookup of objects by their unique IDs
Instructor* LabManagementSystem::findInstructor(int id) {
    for(auto& instr : instructors) {
        if(instr.getId() == id) return &instr;
    }
    return nullptr;
}

TA* LabManagementSystem::findTA(int id) {
    for(auto& ta : tas) {
        if(ta.getId() == id) return &ta;
    }
    return nullptr;
}

Lab* LabManagementSystem::findLab(int id) {
    for(auto& lab : labs) {
        if(lab.getLabId() == id) return &lab;
    }
    return nullptr;
}

Attendant* LabManagementSystem::findAttendant(int id) {
    for(auto& att : attendants) {
        if(att.getId() == id) return &att;
    }
    return nullptr;
}

// Const versions for const methods - I use these in report generation
const Instructor* LabManagementSystem::findInstructor(int id) const {
    for(const auto& instr : instructors) {
        if(instr.getId() == id) return &instr;
    }
    return nullptr;
}

const TA* LabManagementSystem::findTA(int id) const {
    for(const auto& ta : tas) {
        if(ta.getId() == id) return &ta;
    }
    return nullptr;
}

const Lab* LabManagementSystem::findLab(int id) const {
    for(const auto& lab : labs) {
        if(lab.getLabId() == id) return &lab;
    }
    return nullptr;
}

// Display Functions Implementation
// I follow Single Responsibility Principle - only responsible for displaying data
// These provide comprehensive views of all data in the system
void LabManagementSystem::displayAllInstructors() const {
    cout << "\n=== ALL INSTRUCTORS ===\n";
    for(const auto& instr : instructors) {
        instr.display();
        cout << endl;
    }
}

void LabManagementSystem::displayAllTAs() const {
    cout << "\n=== ALL TAs ===\n";
    for(const auto& ta : tas) {
        ta.display();
        cout << endl;
    }
}

void LabManagementSystem::displayAllLabs() const {
    cout << "\n=== ALL LABS ===\n";
    for(const auto& lab : labs) {
        lab.display();
        cout << endl;
    }
}

void LabManagementSystem::displayAllAttendants() const {
    cout << "\n=== ALL ATTENDANTS ===\n";
    for(const auto& att : attendants) {
        att.display();
        cout << endl;
    }
}

// Dummy Data Initialization Implementation
// I demonstrate Factory Pattern usage and comprehensive system testing
// I create sample data for demonstration and testing purposes
void LabManagementSystem::initializeDummyData() {
    cout << "Initializing system with comprehensive dummy data...\n";
    
    // I add instructors with different departments
    addInstructor(Instructor("Dr. Ahmed Hassan", 101, "Computer Science"));
    addInstructor(Instructor("Dr. Fatima Khan", 102, "Computer Science"));
    addInstructor(Instructor("Dr. Muhammad Ali", 103, "Software Engineering"));
    addInstructor(Instructor("Dr. Ayesha Malik", 104, "Computer Science"));
    
    // I add TAs from different academic programs
    addTA(TA("Abdullah Iqbal", 201, "BS Computer Science"));
    addTA(TA("Zainab Raza", 202, "BS Software Engineering"));
    addTA(TA("Hamza Khalid", 203, "BS Computer Science"));
    addTA(TA("Maryam Tariq", 204, "BS Data Science"));
    addTA(TA("Bilal Ahmed", 205, "BS Computer Science"));
    addTA(TA("Sana Akhtar", 206, "BS Software Engineering"));
    
    // I add attendants for different buildings
    addAttendant(Attendant("Rashid Mehmood", 301, "Academic Block"));
    addAttendant(Attendant("Kashif Nawaz", 302, "Lab Block A"));
    addAttendant(Attendant("Imran Haider", 303, "Lab Block B"));
    
    // I create a comprehensive lab schedule with different courses
    Lab lab1(1, "Data Structures Lab", "A", 101);
    lab1.setVenue(Venue("Lab Block A", "Room 201", 302));
    lab1.setSchedule(TimeSlot("Monday", "08:30", "11:00"));
    lab1.addTA(201); // Abdullah Iqbal
    lab1.addTA(203); // Hamza Khalid
    addLab(lab1);
    
    Lab lab2(2, "Database Systems Lab", "B", 102);
    lab2.setVenue(Venue("Lab Block A", "Room 202", 302));
    lab2.setSchedule(TimeSlot("Tuesday", "11:30", "14:00"));
    lab2.addTA(202); // Zainab Raza
    addLab(lab2);
    
    Lab lab3(3, "Operating Systems Lab", "A", 103);
    lab3.setVenue(Venue("Lab Block B", "Room 101", 303));
    lab3.setSchedule(TimeSlot("Wednesday", "08:30", "11:00"));
    lab3.addTA(204); // Maryam Tariq
    lab3.addTA(205); // Bilal Ahmed
    addLab(lab3);
    
    Lab lab4(4, "Web Technologies Lab", "C", 104);
    lab4.setVenue(Venue("Lab Block B", "Room 102", 303));
    lab4.setSchedule(TimeSlot("Thursday", "14:00", "16:30"));
    lab4.addTA(206); // Sana Akhtar
    addLab(lab4);
    
    Lab lab5(5, "Data Structures Lab", "B", 101);
    lab5.setVenue(Venue("Lab Block A", "Room 203", 302));
    lab5.setSchedule(TimeSlot("Friday", "08:30", "11:00"));
    lab5.addTA(201); // Abdullah Iqbal
    addLab(lab5);
    
    // I fill comprehensive timesheet data with various scenarios
    TimeSlot ts1("Monday", "08:35", "11:05");
    ts1.setIsFilled(true);
    fillTimesheet(1, ts1);
    
    TimeSlot ts2("Monday", "08:30", "11:00");
    ts2.setIsFilled(true);
    fillTimesheet(1, ts2);
    
    TimeSlot ts3("Tuesday", "11:35", "14:10");
    ts3.setIsFilled(true);
    fillTimesheet(2, ts3);
    
    TimeSlot ts4("Wednesday", "08:30", "11:00");
    ts4.setIsFilled(true);
    ts4.setIsLeave(true); // I mark this as leave
    fillTimesheet(3, ts4);
    
    TimeSlot ts5("Thursday", "14:05", "16:35");
    ts5.setIsFilled(true);
    fillTimesheet(4, ts5);
    
    TimeSlot ts6("Friday", "08:30", "11:00");
    ts6.setIsFilled(true);
    fillTimesheet(5, ts6);
    
    // I save all the initialized data
    saveData();
    cout << "Comprehensive dummy data initialized successfully!\n";
}

// User Interface Functions
// I separate these from business logic (Single Responsibility Principle)
// These provide clean menu-driven interface for different user roles
void showMainMenu() {
    cout << "\n";
    cout << "========================================================\n";
    cout << "   LABS MANAGEMENT SYSTEM - FAST University Lahore\n";
    cout << "   Demonstrating SOLID Principles & Design Patterns\n";
    cout << "========================================================\n";
    cout << "1.  Academic Officer Menu\n";
    cout << "2.  Attendant Menu\n";
    cout << "3.  HOD Reports Menu\n";
    cout << "4.  Instructor Menu\n";
    cout << "5.  View All Data\n";
    cout << "6.  Initialize Dummy Data\n";
    cout << "0.  Exit\n";
    cout << "========================================================\n";
    cout << "Enter your choice: ";
}

void academicOfficerMenu(LabManagementSystem& system) {
    int choice;
    do {
        cout << "\n=== ACADEMIC OFFICER MENU ===\n";
        cout << "1. Add Instructor\n";
        cout << "2. Add TA\n";
        cout << "3. Add Lab\n";
        cout << "4. Add Attendant\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        
        if(choice == 1) {
            char name[50], dept[30];
            int id;
            cout << "Enter Instructor Name: ";
            cin.getline(name, 50);
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Department: ";
            cin.getline(dept, 30);
            system.addInstructor(Instructor(name, id, dept));
        }
        else if(choice == 2) {
            char name[50], prog[30];
            int id;
            cout << "Enter TA Name: ";
            cin.getline(name, 50);
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Program: ";
            cin.getline(prog, 30);
            system.addTA(TA(name, id, prog));
        }
        else if(choice == 3) {
            char labName[50], section[10], building[30], room[20], day[15], start[10], end[10];
            int labId, instrId, attId, taCount;
            
            cout << "Enter Lab ID: ";
            cin >> labId;
            cin.ignore();
            cout << "Enter Lab Name: ";
            cin.getline(labName, 50);
            cout << "Enter Section: ";
            cin.getline(section, 10);
            cout << "Enter Instructor ID: ";
            cin >> instrId;
            
            Lab newLab(labId, labName, section, instrId);
            
            cout << "Enter Building: ";
            cin.ignore();
            cin.getline(building, 30);
            cout << "Enter Room: ";
            cin.getline(room, 20);
            cout << "Enter Attendant ID: ";
            cin >> attId;
            newLab.setVenue(Venue(building, room, attId));
            
            cout << "Enter Day (e.g., Monday): ";
            cin.ignore();
            cin.getline(day, 15);
            cout << "Enter Start Time (HH:MM): ";
            cin.getline(start, 10);
            cout << "Enter End Time (HH:MM): ";
            cin.getline(end, 10);
            newLab.setSchedule(TimeSlot(day, start, end));
            
            cout << "How many TAs? (max 5): ";
            cin >> taCount;
            for(int i = 0; i < taCount && i < 5; i++) {
                int taId;
                cout << "Enter TA ID " << (i+1) << ": ";
                cin >> taId;
                newLab.addTA(taId);
            }
            
            system.addLab(newLab);
        }
        else if(choice == 4) {
            char name[50], building[30];
            int id;
            cout << "Enter Attendant Name: ";
            cin.getline(name, 50);
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Assigned Building: ";
            cin.getline(building, 30);
            system.addAttendant(Attendant(name, id, building));
        }
    } while(choice != 0);
}

void attendantMenu(LabManagementSystem& system) {
    int choice;
    do {
        cout << "\n=== ATTENDANT MENU ===\n";
        cout << "1. Fill Timesheet\n";
        cout << "2. Mark Leave\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        
        if(choice == 1 || choice == 2) {
            int labId;
            char day[15], start[10], end[10];
            
            cout << "Enter Lab ID: ";
            cin >> labId;
            cin.ignore();
            cout << "Enter Day: ";
            cin.getline(day, 15);
            cout << "Enter Start Time (HH:MM): ";
            cin.getline(start, 10);
            cout << "Enter End Time (HH:MM): ";
            cin.getline(end, 10);
            
            TimeSlot ts(day, start, end);
            ts.setIsFilled(true);
            if(choice == 2) {
                ts.setIsLeave(true);
            }
            
            system.fillTimesheet(labId, ts);
        }
    } while(choice != 0);
}

void hodReportsMenu(LabManagementSystem& system) {
    int choice;
    do {
        cout << "\n=== HOD REPORTS MENU (Strategy Pattern in Action) ===\n";
        cout << "1. Complete Lab Schedule for Entire Week\n";
        cout << "2. Filled Time Sheet for a Week\n";
        cout << "3. Semester Report for a Specific Lab\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        if(choice == 1) {
            // Using Strategy Pattern for weekly schedule
            system.generateWeekSchedule();
        }
        else if(choice == 2) {
            int weekNum;
            cout << "Enter Week Number: ";
            cin >> weekNum;
            // Using Strategy Pattern for weekly timesheet
            system.generateWeekTimesheet(weekNum);
        }
        else if(choice == 3) {
            int labId;
            cout << "Enter Lab ID: ";
            cin >> labId;
            // Using Strategy Pattern for semester report
            system.generateLabSemesterReport(labId);
        }
    } while(choice != 0);
}

void instructorMenu(LabManagementSystem& system) {
    int choice;
    do {
        cout << "\n=== INSTRUCTOR MENU ===\n";
        cout << "1. Request Makeup Lab\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();
        
        if(choice == 1) {
            int labId;
            char day[15], start[10], end[10];
            
            cout << "Enter Lab ID for Makeup: ";
            cin >> labId;
            cin.ignore();
            cout << "Enter Day for Makeup: ";
            cin.getline(day, 15);
            cout << "Enter Start Time (HH:MM): ";
            cin.getline(start, 10);
            cout << "Enter End Time (HH:MM): ";
            cin.getline(end, 10);
            
            TimeSlot makeupSlot(day, start, end);
            system.requestMakeupLab(labId, makeupSlot);
        }
    } while(choice != 0);
}

void viewAllDataMenu(LabManagementSystem& system) {
    int choice;
    do {
        cout << "\n=== VIEW ALL DATA ===\n";
        cout << "1. View All Instructors\n";
        cout << "2. View All TAs\n";
        cout << "3. View All Labs\n";
        cout << "4. View All Attendants\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        if(choice == 1) system.displayAllInstructors();
        else if(choice == 2) system.displayAllTAs();
        else if(choice == 3) system.displayAllLabs();
        else if(choice == 4) system.displayAllAttendants();
    } while(choice != 0);
}

// MAIN FUNCTION - Program Entry Point
// I demonstrate Facade Pattern usage through LabManagementSystem
// I provide centralized control and simplified interface to entire system
int main() {
    // Facade Pattern: Single interface to entire system
    LabManagementSystem system;
    
    cout << "\n";
    cout << "========================================================\n";
    cout << "   Welcome to FAST University Lahore\n";
    cout << "   Labs Management System\n";
    cout << "   Demonstrating SOLID Principles & Design Patterns\n";
    cout << "   Made by: Abdullah Iqbal (23L-0811) 5F\n";
    cout << "========================================================\n";
    
    int choice;
    do {
        showMainMenu();
        cin >> choice;
        
        switch(choice) {
            case 1:
                academicOfficerMenu(system);
                break;
            case 2:
                attendantMenu(system);
                break;
            case 3:
                hodReportsMenu(system);
                break;
            case 4:
                instructorMenu(system);
                break;
            case 5:
                viewAllDataMenu(system);
                break;
            case 6:
                system.initializeDummyData();
                break;
            case 0:
                cout << "\nThank you for using Labs Management System!\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while(choice != 0);
    
    return 0;
}