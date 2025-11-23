# Labs Management System
**FAST University Lahore**

## Overview
The Labs Management System is a C++ application designed to manage laboratory sessions at FAST University Lahore. It handles lab schedules, attendance tracking, timesheet recording, and report generation through a menu-driven interface.

## Features
- Multi-role access (Academic Officer, Attendant, HOD, Instructor)
- Lab section management with instructor and TA assignments
- Schedule vs actual timing tracking
- Comprehensive reporting system
- Binary file-based data persistence
- Makeup lab scheduling support

## System Requirements
- C++ Compiler (g++ recommended)
- Standard C++ libraries
- Windows/Linux/MacOS

## Installation & Compilation

### Compile the project:
```bash
g++ -o labs main.cpp
```

### Run the application:
```bash
./labs
```

## File Structure
```
project/
├── LabsManagement.h    # Header file with all class declarations
├── main.cpp            # Main implementation file
├── instructors.bin     # Binary file for instructor data (auto-generated)
├── tas.bin            # Binary file for TA data (auto-generated)
├── labs.bin           # Binary file for lab data (auto-generated)
└── attendants.bin     # Binary file for attendant data (auto-generated)
```

## How to Use

### First Run
1. Run the application
2. Select option **6** from main menu to "Initialize Dummy Data"
3. This will populate the system with sample data

### Role-Based Operations

**Academic Officer (Option 1)**
- Add instructors, TAs, attendants
- Create lab sections
- Assign instructors and TAs to labs
- Set lab schedules and venues

**Attendant (Option 2)**
- Fill lab timesheets with actual start/end times
- Mark labs as leave

**HOD (Option 3)**
- Generate weekly lab schedule
- Generate weekly timesheet report
- Generate semester lab report with contact hours

**Instructor (Option 4)**
- Request makeup lab sessions
- View lab schedules

### View Data (Option 5)
- View all instructors
- View all TAs
- View all labs
- View all attendants

## Sample Data
The system includes dummy data with:
- 4 Instructors (Dr. Ahmed Hassan, Dr. Fatima Khan, Dr. Muhammad Ali, Dr. Ayesha Malik)
- 6 TAs including Abdullah Iqbal
- 3 Attendants
- 5 Lab sections across the week
- Pre-filled timesheet entries

## Binary File Format
Data is stored in binary format (.bin files) for efficient storage and retrieval:
- Each file stores a count followed by serialized objects
- Automatic save on exit
- Automatic load on startup

## Design Patterns Implemented
1. **Singleton Pattern** - FileManager (single instance for file operations)
2. **Factory Pattern** - PersonFactory (centralized object creation)
3. **Strategy Pattern** - IReport interface (multiple report strategies)
4. **Facade Pattern** - LabManagementSystem (simplified interface)

## SOLID Principles
- **Single Responsibility**: Each class has one clear purpose
- **Open/Closed**: Extensible via inheritance without modification
- **Liskov Substitution**: Derived classes substitutable for base classes
- **Interface Segregation**: Specific interfaces (IReport, IFileHandler)
- **Dependency Inversion**: Depends on abstractions, not concrete classes

## Code Quality Metrics (CCCC)
- Total Modules: 17
- Lines of Code: 853
- WMC: 8-25 (well-distributed)
- DIT: Maximum 1 (shallow inheritance)
- CBO: ≤5 (low coupling)
- High cohesion achieved

## Class Hierarchy
```
Person (abstract)
├── Instructor
├── TA
└── Attendant

IReport (interface)
├── WeekScheduleReport
├── WeekTimesheetReport
└── SemesterLabReport

IFileHandler (interface)
└── FileManager (Singleton)

Lab (composition with Venue and TimeSlot)
LabManagementSystem (Facade)
PersonFactory (Factory)
```

## Reports Available

### 1. Weekly Lab Schedule
Shows complete schedule for all labs across Monday-Friday with instructor and TA details.

### 2. Weekly Timesheet
Displays actual attendance records with start/end times for a specified week.

### 3. Semester Lab Report
Comprehensive report including:
- All session details
- Total contact hours
- Leave records
- Session-by-session breakdown

## Troubleshooting

**Problem: Binary files not found**
- Solution: Run option 6 to initialize dummy data first

**Problem: Compilation errors**
- Solution: Ensure you're using C++11 or later: `g++ -std=c++11 -o labs main.cpp`

**Problem: Data not saving**
- Solution: Check write permissions in the directory

## Developer
**Name**: Abdullah Iqbal  
**Institution**: FAST University Lahore  
**Course**: Software Design & Analysis  

## License
Educational project for academic purposes.

## Notes
- All data is stored locally in binary files
- No database required
- No internet connection needed
- Cross-platform compatible
