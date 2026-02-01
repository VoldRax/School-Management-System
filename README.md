# Student Management System

A console-based student management system written in C that allows you to add, view, update, and delete student records with automatic grade calculation.

## Features

- **Add Students**: Register new students with their details and subject marks
- **View All Students**: Display all registered students in a formatted table
- **Search Students**: Find specific students by roll number
- **Update Records**: Modify existing student information
- **Delete Records**: Remove individual students or all records at once
- **Automatic Grading**: Calculates grades based on average marks
- **Data Persistence**: Stores student records in a binary file
- **Input Validation**: Comprehensive validation for all user inputs

## Subjects Tracked

The system tracks marks for 5 subjects:
- Mathematics
- Physics
- Chemistry
- English
- Computer Science

## Grading System

Grades are assigned based on average percentage:
- **A**: 90% and above
- **B**: 80% - 89%
- **C**: 70% - 79%
- **D**: 60% - 69%
- **E**: 50% - 59%
- **F**: Below 50%

## System Requirements

- **Operating System**: Windows
- **Compiler**: GCC (MinGW) or any C compiler supporting Windows API
- **Libraries Required**: 
  - `stdio.h`
  - `string.h`
  - `stdlib.h`
  - `conio.h`
  - `windows.h`
  - `ctype.h`

## Installation

1. **Clone or download** the source code file (`student_management.c`)

2. **Compile the program** using GCC:
   ```bash
   gcc student_management.c -o student_management.exe
   ```

3. **Run the executable**:
   ```bash
   student_management.exe
   ```

## Data Storage

Student records are automatically saved in:
```
C:\Users\<YourUsername>\AppData\Roaming\VoldRaxSMS\students.dat
```

The program creates this directory automatically on first run. If the directory cannot be created, it falls back to storing `students.dat` in the current working directory.

## Usage Guide

### Main Menu Options

```
1. Add Student       - Register a new student
2. Display All       - View all student records
3. Search Student    - Find student by roll number
4. Update Student    - Modify existing student details
5. Delete Student    - Remove a specific student
6. Delete All        - Clear all student records
0. Exit             - Close the application
```

### Adding a Student

1. Select option `1` from the main menu
2. Enter student name (cannot be empty)
3. Enter a unique roll number (must be positive)
4. Enter age (between 3 and 20)
5. Enter marks for each subject (0-100)
6. Grade is calculated automatically

### Searching for a Student

1. Select option `3` from the main menu
2. Enter the roll number to search
3. Complete student details will be displayed if found

### Updating a Student

1. Select option `4` from the main menu
2. Enter the roll number of the student to update
3. Enter new details (name, age, marks)
4. Grade is recalculated automatically

### Deleting Records

**Delete Single Student:**
1. Select option `5` from the main menu
2. Enter the roll number to delete
3. Confirm deletion

**Delete All Students:**
1. Select option `6` from the main menu
2. Confirm by typing `y` or `Y`
3. All records will be permanently deleted

## Input Validation

The system includes robust input validation:
- **Names**: Cannot be empty or contain only whitespace
- **Roll Numbers**: Must be positive integers and unique
- **Age**: Must be between 3 and 20
- **Marks**: Must be numeric values between 0 and 100
- **Menu Choices**: Must be valid numeric options

## File Structure

```
student_management.c    - Main source code file
students.dat           - Binary data file (auto-generated)
README.md              - This file
```

## Data Structure

Each student record contains:
```c
- Roll Number (int)
- Name (string, max 64 characters)
- Age (int)
- Marks (float array for 5 subjects)
- Grade (char)
```

## Error Handling

The program handles various error scenarios:
- File read/write errors
- Invalid input formats
- Duplicate roll numbers
- Empty or non-existent records
- Out-of-range values

## Limitations

- Maximum of 5 subjects (can be modified in source code)
- Student name limited to 64 characters
- Age restricted to 3-20 years
- Windows-specific (uses `conio.h` and `windows.h`)

## Future Enhancements

Potential improvements:
- Cross-platform compatibility (Linux/Mac support)
- Export records to CSV/Excel
- Generate report cards
- Sort students by various criteria
- Search by name
- Attendance tracking
- Backup/restore functionality

## Troubleshooting

**Program doesn't compile:**
- Ensure you have MinGW or another Windows C compiler installed
- Check that all required header files are available

**Data file not found:**
- The program creates the data file automatically
- Check your AppData folder or current directory

**Input validation errors:**
- Ensure you're entering data in the correct format
- Don't leave inputs empty
- Use numeric values where required

## Credits

**Developer**: VoldRax  
**Version**: 1.0  
**License**: Free to use and modify

## Support

For issues or questions, please review the source code comments or modify the program according to your needs.

---

**Note**: This is a console-based application designed for educational purposes and small-scale student record management.
