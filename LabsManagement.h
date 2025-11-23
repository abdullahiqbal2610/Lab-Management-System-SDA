#ifndef LABSMANAGEMENT_H
#define LABSMANAGEMENT_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <iomanip>
#include <memory>

using namespace std;

// Forward declarations
class Person;
class Instructor;
class TA;
class Venue;
class TimeSlot;
class Lab;
class Attendant;
class IReport;
class IFileHandler;

// IReport interface - Strategy Pattern for report generation
// Different report types implement this interface
// Easy to add new reports without changing existing code
class IReport {
public:
    virtual ~IReport() {}
    virtual void generate() const = 0;  // Pure virtual - must be implemented by subclasses
};

// Interface for file operations - Dependency Inversion Principle
// Depend on abstraction instead of concrete FileManager
// Easy to swap file handling implementation later
class IFileHandler {
public:
    virtual ~IFileHandler() {}
    virtual bool save(const void* data, size_t size, const char* filename) = 0;
    virtual bool load(void* data, size_t size, const char* filename) = 0;
};

// Base Person class with common attributes
// All person types (instructor, TA, attendant) inherit from this
// Virtual destructor for proper polymorphism
class Person {
protected:
    char name[50];  // Person's name
    int id;         // Unique identifier
public:
    // Default constructor
    Person() : id(0) { strcpy(name, ""); }
    
    // Parameterized constructor
    Person(const char* n, int i) : id(i) { 
        strncpy(name, n, 49); 
        name[49] = '\0'; 
    }
    
    // Virtual destructor for derived classes
    virtual ~Person() {}
    
    // Getters with basic encapsulation
    const char* getName() const { return name; }
    int getId() const { return id; }
    
    // Setters
    void setName(const char* n) { strncpy(name, n, 49); name[49] = '\0'; }
    void setId(int i) { id = i; }
    
    // Virtual display method for polymorphism
    virtual void display() const {
        cout << "ID: " << id << ", Name: " << name;
    }
};

// Instructor class - inherits from Person
// Adds department field for instructor-specific data
// Satisfies Liskov Substitution Principle
class Instructor : public Person {
private:
    char department[30];  // Department name
public:
    // Constructors
    Instructor() : Person() { strcpy(department, ""); }
    Instructor(const char* n, int i, const char* dept) : Person(n, i) {
        strncpy(department, dept, 29);
        department[29] = '\0';
    }
    
    // Department accessors
    const char* getDepartment() const { return department; }
    void setDepartment(const char* d) { 
        strncpy(department, d, 29); 
        department[29] = '\0'; 
    }
    
    // Override display method from Person
    void display() const override {
        Person::display();
        cout << ", Department: " << department;
    }
};

// TA (Teaching Assistant) class - inherits from Person
// Stores program information like MS CS, MS SE etc.
class TA : public Person {
private:
    char program[30];  // Academic program
public:
    // Constructors
    TA() : Person() { strcpy(program, ""); }
    TA(const char* n, int i, const char* prog) : Person(n, i) {
        strncpy(program, prog, 29);
        program[29] = '\0';
    }
    
    // Program accessors
    const char* getProgram() const { return program; }
    void setProgram(const char* p) { 
        strncpy(program, p, 29); 
        program[29] = '\0'; 
    }
    
    // Override display method
    void display() const override {
        Person::display();
        cout << ", Program: " << program;
    }
};

// Attendant class - one per building
// Tracks which building they're assigned to monitor
class Attendant : public Person {
private:
    char assignedBuilding[30];  // Building assignment
public:
    // Constructors
    Attendant() : Person() { strcpy(assignedBuilding, ""); }
    Attendant(const char* n, int i, const char* building) : Person(n, i) {
        strncpy(assignedBuilding, building, 29);
        assignedBuilding[29] = '\0';
    }
    
    // Building accessors
    const char* getAssignedBuilding() const { return assignedBuilding; }
    void setAssignedBuilding(const char* b) { 
        strncpy(assignedBuilding, b, 29); 
        assignedBuilding[29] = '\0'; 
    }
    
    // Override display method
    void display() const override {
        Person::display();
        cout << ", Building: " << assignedBuilding;
    }
};

// Venue class - represents building and room location
// Keeps track of which attendant monitors the venue
class Venue {
private:
    char building[30];  // Building name
    char room[20];      // Room number
    int attendantId;    // Assigned attendant ID
public:
    // Constructors
    Venue() : attendantId(0) { 
        strcpy(building, ""); 
        strcpy(room, ""); 
    }
    Venue(const char* b, const char* r, int aId) : attendantId(aId) {
        strncpy(building, b, 29); building[29] = '\0';
        strncpy(room, r, 19); room[19] = '\0';
    }
    
    // Accessor methods
    const char* getBuilding() const { return building; }
    const char* getRoom() const { return room; }
    int getAttendantId() const { return attendantId; }
    
    // Mutator methods
    void setBuilding(const char* b) { strncpy(building, b, 29); building[29] = '\0'; }
    void setRoom(const char* r) { strncpy(room, r, 19); room[19] = '\0'; }
    void setAttendantId(int id) { attendantId = id; }
    
    // Display venue information
    void display() const {
        cout << building << " - " << room;
    }
};

// TimeSlot class - handles both schedule and timesheet entries
// isFilled flag indicates actual data vs schedule
// isLeave marks if the lab was cancelled/leave
class TimeSlot {
private:
    char day[15];       // Day of week
    char startTime[10]; // Start time (HH:MM)
    char endTime[10];   // End time (HH:MM)
    bool isFilled;      // Whether timeslot has actual data
    bool isLeave;       // Whether lab was cancelled
public:
    // Constructors
    TimeSlot() : isFilled(false), isLeave(false) {
        strcpy(day, "");
        strcpy(startTime, "");
        strcpy(endTime, "");
    }
    TimeSlot(const char* d, const char* st, const char* et) 
        : isFilled(false), isLeave(false) {
        strncpy(day, d, 14); day[14] = '\0';
        strncpy(startTime, st, 9); startTime[9] = '\0';
        strncpy(endTime, et, 9); endTime[9] = '\0';
    }
    
    // Accessor methods
    const char* getDay() const { return day; }
    const char* getStartTime() const { return startTime; }
    const char* getEndTime() const { return endTime; }
    bool getIsFilled() const { return isFilled; }
    bool getIsLeave() const { return isLeave; }
    
    // Mutator methods
    void setDay(const char* d) { strncpy(day, d, 14); day[14] = '\0'; }
    void setStartTime(const char* st) { strncpy(startTime, st, 9); startTime[9] = '\0'; }
    void setEndTime(const char* et) { strncpy(endTime, et, 9); endTime[9] = '\0'; }
    void setIsFilled(bool f) { isFilled = f; }
    void setIsLeave(bool l) { isLeave = l; }
    
    // Calculate duration in hours from start and end time
    float getDuration() const {
        int sh, sm, eh, em;
        sscanf(startTime, "%d:%d", &sh, &sm);
        sscanf(endTime, "%d:%d", &eh, &em);
        return ((eh * 60 + em) - (sh * 60 + sm)) / 60.0f;
    }
    
    // Display timeslot information
    void display() const {
        cout << day << " " << startTime << "-" << endTime;
        if (isLeave) cout << " (Leave)";
    }
};

// Lab class - main entity representing a laboratory session
// Composition: Lab HAS-A Venue, HAS-A TimeSlot(s)
// Can have 1 instructor and up to 5 TAs
// Stores both schedule (planned) and timesheets (actual)
class Lab {
private:
    int labId;              // Unique lab identifier
    char labName[50];       // Lab course name
    char section[10];       // Section identifier
    int instructorId;       // Assigned instructor ID
    int taIds[5];           // Array of TA IDs (max 5)
    int taCount;            // Current number of TAs
    Venue venue;            // Composition - lab owns venue
    TimeSlot schedule;      // Planned timings
    TimeSlot timesheets[20];// Actual timings - max 20 entries
    int timesheetCount;     // Current timesheet entries
    bool isMakeup;          // Whether this is a makeup lab
    
public:
    // Default constructor
    Lab() : labId(0), instructorId(0), taCount(0), timesheetCount(0), isMakeup(false) {
        strcpy(labName, "");
        strcpy(section, "");
        for(int i = 0; i < 5; i++) taIds[i] = 0;
    }
    
    // Parameterized constructor
    Lab(int id, const char* name, const char* sec, int instrId) 
        : labId(id), instructorId(instrId), taCount(0), timesheetCount(0), isMakeup(false) {
        strncpy(labName, name, 49); labName[49] = '\0';
        strncpy(section, sec, 9); section[9] = '\0';
        for(int i = 0; i < 5; i++) taIds[i] = 0;
    }
    
    // Getter methods
    int getLabId() const { return labId; }
    const char* getLabName() const { return labName; }
    const char* getSection() const { return section; }
    int getInstructorId() const { return instructorId; }
    int getTACount() const { return taCount; }
    int getTAId(int index) const { return (index < taCount) ? taIds[index] : 0; }
    const Venue& getVenue() const { return venue; }
    const TimeSlot& getSchedule() const { return schedule; }
    int getTimesheetCount() const { return timesheetCount; }
    const TimeSlot& getTimesheet(int index) const { return timesheets[index]; }
    bool getIsMakeup() const { return isMakeup; }
    
    // Setter methods
    void setLabId(int id) { labId = id; }
    void setLabName(const char* n) { strncpy(labName, n, 49); labName[49] = '\0'; }
    void setSection(const char* s) { strncpy(section, s, 9); section[9] = '\0'; }
    void setInstructorId(int id) { instructorId = id; }
    void setVenue(const Venue& v) { venue = v; }
    void setSchedule(const TimeSlot& ts) { schedule = ts; }
    void setIsMakeup(bool m) { isMakeup = m; }
    
    // Add a TA to the lab (maximum 5)
    bool addTA(int taId) {
        if (taCount < 5) {
            taIds[taCount++] = taId;
            return true;
        }
        return false;
    }
    
    // Add timesheet entry (maximum 20)
    bool addTimesheet(const TimeSlot& ts) {
        if (timesheetCount < 20) {
            timesheets[timesheetCount++] = ts;
            return true;
        }
        return false;
    }
    
    // Calculate total contact hours (excluding leaves)
    float getTotalContactHours() const {
        float total = 0.0f;
        for(int i = 0; i < timesheetCount; i++) {
            if(timesheets[i].getIsFilled() && !timesheets[i].getIsLeave()) {
                total += timesheets[i].getDuration();
            }
        }
        return total;
    }
    
    // Count how many times lab was marked as leave
    int getLeaveCount() const {
        int count = 0;
        for(int i = 0; i < timesheetCount; i++) {
            if(timesheets[i].getIsLeave()) count++;
        }
        return count;
    }
    
    // Display lab information
    void display() const {
        cout << "Lab ID: " << labId << ", Name: " << labName 
             << ", Section: " << section << endl;
        cout << "Instructor ID: " << instructorId << ", TAs: ";
        for(int i = 0; i < taCount; i++) {
            cout << taIds[i];
            if(i < taCount - 1) cout << ", ";
        }
        cout << endl;
        cout << "Venue: "; venue.display(); cout << endl;
        cout << "Schedule: "; schedule.display(); cout << endl;
        if(isMakeup) cout << "(Makeup Lab)" << endl;
    }
};

// FileManager - Singleton Pattern implementation
// Only one instance exists throughout program
// Handles all file I/O operations
class FileManager : public IFileHandler {
private:
    static FileManager* instance;  // Static singleton instance
    
    // Private constructor - cannot create from outside
    FileManager() {}
    
public:
    // Get the single instance (Singleton pattern)
    static FileManager* getInstance() {
        if (instance == nullptr) {
            instance = new FileManager();
        }
        return instance;
    }
    
    // Delete copy constructor and assignment operator
    // Prevents copying the singleton instance
    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;
    
    // Implement IFileHandler interface methods
    bool save(const void* data, size_t size, const char* filename) override {
        ofstream out(filename, ios::binary);
        if(out.is_open()) {
            out.write((const char*)data, size);
            out.close();
            return true;
        }
        return false;
    }
    
    bool load(void* data, size_t size, const char* filename) override {
        ifstream in(filename, ios::binary);
        if(in.is_open()) {
            in.read((char*)data, size);
            in.close();
            return true;
        }
        return false;
    }
    
    // Template functions for saving/loading vectors
    // Makes it easy to save any vector type
    template<typename T>
    bool saveVector(const vector<T>& vec, const char* filename) {
        ofstream out(filename, ios::binary);
        if(out.is_open()) {
            int count = vec.size();
            out.write((char*)&count, sizeof(int));
            for(const auto& item : vec) {
                out.write((char*)&item, sizeof(T));
            }
            out.close();
            return true;
        }
        return false;
    }
    
    template<typename T>
    bool loadVector(vector<T>& vec, const char* filename) {
        ifstream in(filename, ios::binary);
        if(in.is_open()) {
            int count;
            in.read((char*)&count, sizeof(int));
            vec.resize(count);
            for(int i = 0; i < count; i++) {
                in.read((char*)&vec[i], sizeof(T));
            }
            in.close();
            return true;
        }
        return false;
    }
};

// Factory Pattern for creating Person objects
// Centralizes object creation logic
class PersonFactory {
public:
    // Enum for different person types
    enum PersonType { INSTRUCTOR, TA_TYPE, ATTENDANT };
    
    // Factory method - returns appropriate Person subtype
    static Person* createPerson(PersonType type, const char* name, int id, const char* extra) {
        switch(type) {
            case INSTRUCTOR:
                return new Instructor(name, id, extra);
            case TA_TYPE:
                return new TA(name, id, extra);
            case ATTENDANT:
                return new Attendant(name, id, extra);
            default:
                return nullptr;
        }
    }
};

// Strategy Pattern - WeekScheduleReport implementation
// Generates weekly schedule showing all labs with details
class WeekScheduleReport : public IReport {
private:
    const vector<Lab>* labs;           // Pointer to labs vector
    const vector<Instructor>* instructors; // Pointer to instructors vector
    const vector<TA>* tas;             // Pointer to TAs vector
    
public:
    // Constructor with dependency injection
    WeekScheduleReport(const vector<Lab>* l, const vector<Instructor>* i, const vector<TA>* t)
        : labs(l), instructors(i), tas(t) {}
    
    // Generate weekly schedule report
    void generate() const override;
};

// Strategy Pattern - WeekTimesheetReport implementation
// Generates timesheet report for a specific week
class WeekTimesheetReport : public IReport {
private:
    const vector<Lab>* labs;   // Pointer to labs vector
    int weekNumber;            // Week number for report
    
public:
    // Constructor with week number
    WeekTimesheetReport(const vector<Lab>* l, int week)
        : labs(l), weekNumber(week) {}
    
    // Generate weekly timesheet report
    void generate() const override;
};

// Strategy Pattern - SemesterLabReport implementation
// Detailed report for one lab showing all sessions in semester
class SemesterLabReport : public IReport {
private:
    const Lab* lab;                    // Pointer to specific lab
    const vector<Instructor>* instructors; // Pointer to instructors
    const vector<TA>* tas;             // Pointer to TAs
    
public:
    // Constructor for specific lab report
    SemesterLabReport(const Lab* l, const vector<Instructor>* i, const vector<TA>* t)
        : lab(l), instructors(i), tas(t) {}
    
    // Generate semester lab report
    void generate() const override;
};

// Main system class - Facade Pattern implementation
// Provides simple interface to all complex operations
// Coordinates file operations, reports, data management
class LabManagementSystem {
private:
    vector<Instructor> instructors;    // All instructors
    vector<TA> tas;                    // All teaching assistants
    vector<Lab> labs;                  // All laboratory sessions
    vector<Attendant> attendants;      // All lab attendants
    
    IFileHandler* fileHandler;         // File handler interface
    
    // File names for persistence
    const char* INSTRUCTOR_FILE = "instructors.bin";
    const char* TA_FILE = "tas.bin";
    const char* LAB_FILE = "labs.bin";
    const char* ATTENDANT_FILE = "attendants.bin";
    
public:
    // Constructor - initializes file handler and loads data
    LabManagementSystem() {
        fileHandler = FileManager::getInstance();  // Get singleton instance
        loadData();
    }
    
    // Destructor - auto save on exit
    ~LabManagementSystem() {
        saveData();
    }
    
    // Data persistence methods
    void saveData();
    void loadData();
    
    // Academic officer functions
    void addInstructor(const Instructor& instr);
    void addTA(const TA& ta);
    void addLab(const Lab& lab);
    void addAttendant(const Attendant& att);
    
    // Attendant fills timesheet for a lab
    void fillTimesheet(int labId, const TimeSlot& timesheet);
    
    // HOD generates reports using Strategy pattern
    void generateReport(IReport* reportStrategy) const {
        if(reportStrategy) {
            reportStrategy->generate();
        }
    }
    
    // Specific report generation methods
    void generateWeekSchedule() const;
    void generateWeekTimesheet(int weekNum) const;
    void generateLabSemesterReport(int labId) const;
    
    // Instructor can request makeup lab
    void requestMakeupLab(int labId, const TimeSlot& makeupSchedule);
    
    // Helper functions to find objects by ID
    Instructor* findInstructor(int id);
    TA* findTA(int id);
    Lab* findLab(int id);
    Attendant* findAttendant(int id);
    
    // Const versions for const methods
    const Instructor* findInstructor(int id) const;
    const TA* findTA(int id) const;
    const Lab* findLab(int id) const;
    
    // Getters for report generation
    const vector<Lab>& getLabs() const { return labs; }
    const vector<Instructor>& getInstructors() const { return instructors; }
    const vector<TA>& getTAs() const { return tas; }
    
    // Display all records methods
    void displayAllInstructors() const;
    void displayAllTAs() const;
    void displayAllLabs() const;
    void displayAllAttendants() const;
    
    // Initialize system with sample data
    void initializeDummyData();
};

#endif

// Summary of what I implemented:
// - 4 design patterns: Singleton, Factory, Strategy, Facade
// - All 5 SOLID principles
// - OOP concepts: inheritance, polymorphism, encapsulation, composition
// - Good CK metrics: low WMC, shallow DIT, low CBO, high cohesion