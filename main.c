#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>   // for getch()
#include <windows.h> // for CreateDirectory
#include <ctype.h>   // for isspace()

#define MAX_SUBJECTS 5

char subjects[][20] = {"Maths", "Physics", "Chemistry", "English", "Computer Science"};
int numOfSubjects = MAX_SUBJECTS;

typedef struct {
    int rollNo;
    char name[64];
    int age;
    float marks[MAX_SUBJECTS];
    char grade;
} Student;

// Function to get automated file path
void getDataFilePath(char *path) {
    char *appdata = getenv("APPDATA"); // C:\Users\<User>\AppData\Roaming
    if (appdata == NULL) {
        strcpy(path, "students.dat"); // fallback
        return;
    }

    snprintf(path, 256, "%s\\VoldRaxSMS", appdata);
    CreateDirectory(path, NULL); // Create folder if it doesn't exist
    
    size_t len = strlen(path);
    if (len < 256 - 14) {
        strcat(path, "\\students.dat");
    }
}

// Calculate grade based on sum of marks
char calculateGrade(float sum) {
    float percentage = sum / MAX_SUBJECTS;
    if (percentage >= 90) return 'A';
    else if (percentage >= 80) return 'B';
    else if (percentage >= 70) return 'C';
    else if (percentage >= 60) return 'D';
    else if (percentage >= 50) return 'E';
    else return 'F';
}

// Remove newline from strings
void removeNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

// Check if string is empty or contains only whitespace
int isEmptyOrWhitespace(const char *s) {
    if (s == NULL || *s == '\0') {
        return 1;  // Empty string
    }
    
    // Check if all characters are whitespace
    while (*s) {
        if (!isspace((unsigned char)*s)) {
            return 0;  // Found a non-whitespace character
        }
        s++;
    }
    return 1;  // All whitespace
}

// Get non-empty string input with validation
void getNonEmptyString(char *buffer, size_t size, const char *prompt) {
    while (1) {
        printf("%s", prompt);
        
        if (fgets(buffer, size, stdin) == NULL) {
            printf("Error reading input! Please try again.\n");
            continue;
        }
        
        removeNewline(buffer);
        
        // Check if input is empty or only whitespace
        if (isEmptyOrWhitespace(buffer)) {
            printf("Error: Input cannot be empty! Please enter a valid value.\n");
            continue;
        }
        
        // Valid non-empty input
        break;
    }
}

// Table print helpers
void printTableHeader() {
    printf("+------+----------------------+-----+-------+\n");
    printf("| Roll | Name                 | Age | Grade |\n");
    printf("+------+----------------------+-----+-------+\n");
}

void printTableRow(const Student *s) {
    printf("| %-4d | %-20s | %-3d | %-5c |\n",
           s->rollNo, s->name, s->age, s->grade);
}

void printTableFooter() {
    printf("+------+----------------------+-----+-------+\n");
}

// Print detailed student info
void printStudent(const Student *s) {
    printf("\n========================================\n");
    printf("            STUDENT DETAILS             \n");
    printf("========================================\n");
    printf("Name      : %s\n", s->name);
    printf("Roll No   : %d\n", s->rollNo);
    printf("Age       : %d\n", s->age);
    printf("Grade     : %c\n", s->grade);

    printf("\n--------------- MARKS ------------------\n");
    printf("+----------------------+--------+\n");
    printf("| Subject              | Marks  |\n");
    printf("+----------------------+--------+\n");

    for (int i = 0; i < numOfSubjects; i++) {
        printf("| %-20s | %6.2f |\n", subjects[i], s->marks[i]);
    }

    printf("+----------------------+--------+\n");
    printf("========================================\n");
}

// Validate marks input
void validateMarks(Student *student, int i) {
    char input[100];
    char *endptr;
    
    while (1) {
        printf("Enter marks in %s (0-100): ", subjects[i]);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input! Please try again.\n");
            continue;
        }
        
        removeNewline(input);
        
        // Check if input is empty
        if (isEmptyOrWhitespace(input)) {
            printf("Error: Input cannot be empty! Please enter marks.\n");
            continue;
        }
        
        // Try to convert to float
        student->marks[i] = strtof(input, &endptr);
        
        // Check if conversion was successful
        if (*endptr != '\0' && !isspace((unsigned char)*endptr)) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        // Validate range
        if (student->marks[i] < 0 || student->marks[i] > 100) {
            printf("Marks must be between 0 and 100!\n");
            continue;
        }
        
        // Valid input
        break;
    }
}

// Validate roll number input
int inputValidRollNo() {
    char input[100];
    char *endptr;
    int roll;
    
    while (1) {
        printf("Enter roll number: ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input! Please try again.\n");
            continue;
        }
        
        removeNewline(input);
        
        // Check if input is empty
        if (isEmptyOrWhitespace(input)) {
            printf("Error: Input cannot be empty! Please enter a roll number.\n");
            continue;
        }
        
        // Try to convert to integer
        roll = (int)strtol(input, &endptr, 10);
        
        // Check if conversion was successful
        if (*endptr != '\0' && !isspace((unsigned char)*endptr)) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        // Validate value
        if (roll <= 0) {
            printf("Roll number must be positive.\n");
            continue;
        }
        
        return roll;
    }
}

// Check if roll number exists
int rollExists(int rollNo, const char *filePath) {
    Student s;
    FILE *file = fopen(filePath, "rb");
    if (file == NULL) return 0;

    while (fread(&s, sizeof(Student), 1, file)) {
        if (s.rollNo == rollNo) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

// Get unique roll number
int getUniqueRollNo(const char *filePath) {
    int roll;
    while (1) {
        roll = inputValidRollNo();
        if (rollExists(roll, filePath)) {
            printf("Roll number already exists!\n");
        } else {
            return roll;
        }
    }
}

// Validate age input
int getValidAge() {
    char input[100];
    char *endptr;
    int age;
    
    while (1) {
        printf("Enter age (3-20): ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input! Please try again.\n");
            continue;
        }
        
        removeNewline(input);
        
        // Check if input is empty
        if (isEmptyOrWhitespace(input)) {
            printf("Error: Input cannot be empty! Please enter age.\n");
            continue;
        }
        
        // Try to convert to integer
        age = (int)strtol(input, &endptr, 10);
        
        // Check if conversion was successful
        if (*endptr != '\0' && !isspace((unsigned char)*endptr)) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        // Validate range
        if (age < 3 || age > 20) {
            printf("Age must be between 3 and 20.\n");
            continue;
        }
        
        return age;
    }
}

// Add a new student
void addStudent(const char *filePath) {
    Student student;
    float sum = 0;

    getNonEmptyString(student.name, sizeof(student.name), "Enter student's name: ");
    student.rollNo = getUniqueRollNo(filePath);
    student.age = getValidAge();

    for (int i = 0; i < numOfSubjects; i++) {
        validateMarks(&student, i);
        sum += student.marks[i];
    }

    student.grade = calculateGrade(sum);

    FILE *file = fopen(filePath, "ab");
    if (file == NULL) {
        printf("File error!\n");
        return;
    }

    fwrite(&student, sizeof(Student), 1, file);
    fclose(file);

    printf("\nStudent added successfully!\n");
}

// Search student by roll number
void searchStudent(const char *filePath) {
    Student student;
    int searchRoll;
    int found = 0;

    searchRoll = inputValidRollNo();

    FILE *file = fopen(filePath, "rb");
    if (file == NULL) {
        printf("File not found!\n");
        return;
    }

    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.rollNo == searchRoll) {
            printStudent(&student);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
        printf("Student not found!\n");
}

// Update student info
void updateStudent(const char *filePath) {
    FILE *file, *temp;
    Student student;
    int searchRoll;
    int found = 0;
    
    char tempPath[256];
    snprintf(tempPath, sizeof(tempPath), "%s.tmp", filePath);

    searchRoll = inputValidRollNo();

    file = fopen(filePath, "rb");
    temp = fopen(tempPath, "wb");
    if (file == NULL || temp == NULL) {
        printf("File error!\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        return;
    }

    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.rollNo == searchRoll) {
            found = 1;
            float sum = 0;

            printf("\nStudent found. Enter new details:\n");

            getNonEmptyString(student.name, sizeof(student.name), "Enter new name: ");
            student.age = getValidAge();

            for (int i = 0; i < numOfSubjects; i++) {
                validateMarks(&student, i);
                sum += student.marks[i];
            }

            student.grade = calculateGrade(sum);
        }

        fwrite(&student, sizeof(Student), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove(filePath);
    rename(tempPath, filePath);

    if (found)
        printf("\nStudent updated successfully!\n");
    else
        printf("Student not found!\n");
}

// Count students
int countStudents(const char *filePath) {
    FILE *file = fopen(filePath, "rb");
    if (file == NULL) return 0;

    Student student;
    int count = 0;
    while (fread(&student, sizeof(Student), 1, file)) count++;
    fclose(file);
    return count;
}

// Display all students
void displayAllStudents(const char *filePath) {
    int total = countStudents(filePath);
    if (total == 0) {
        printf("No student records found.\n");
        return;
    }

    Student student;
    FILE *file = fopen(filePath, "rb");

    printTableHeader();
    while (fread(&student, sizeof(Student), 1, file)) {
        printTableRow(&student);
    }
    printTableFooter();

    printf("\nTotal students: %d\n", total);

    fclose(file);
}

// Delete a student
void deleteStudent(const char *filePath) {
    Student student;
    int searchRoll;
    int found = 0;
    
    char tempPath[256];
    snprintf(tempPath, sizeof(tempPath), "%s.tmp", filePath);

    searchRoll = inputValidRollNo();

    FILE *file = fopen(filePath, "rb");
    FILE *temp = fopen(tempPath, "wb");
    if (file == NULL || temp == NULL) {
        printf("File error!\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        return;
    }

    while (fread(&student, sizeof(Student), 1, file)) {
        if (student.rollNo == searchRoll) {
            found = 1;
            continue; // skip writing → deleted
        }
        fwrite(&student, sizeof(Student), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove(filePath);
    rename(tempPath, filePath);

    if (found) {
        printf("\nStudent deleted successfully!\n");
    } else {
        printf("Student not found!\n");
    }
}

// Delete all students
void deleteAllStudents(const char *filePath) {
    int total = countStudents(filePath);
    if (total == 0) {
        printf("No student records to delete.\n");
        return;
    }

    char confirm[10];
    printf("WARNING: This will delete all %d student records!\n", total);
    
    getNonEmptyString(confirm, sizeof(confirm), "Are you sure? (y/n): ");
    
    if (confirm[0] != 'y' && confirm[0] != 'Y') {
        printf("Operation cancelled.\n");
        return;
    }

    if (remove(filePath) == 0)
        printf("\nAll student records deleted successfully!\n");
    else
        printf("File could not be deleted.\n");
}

// Press any key to continue
void pressAnyKey() {
    printf("\nPress any key to continue...");
    getch();
}

// Print header
void printHeader(const char *title) {
    system("cls");
    printf("+========================================+\n");
    printf("|      STUDENT MANAGEMENT SYSTEM         |\n");
    printf("|      %s\n", title);
    printf("+========================================+\n");
    printf("|           (c) VoldRax                  |\n");
    printf("+========================================+\n\n");
}

// Validate menu choice input
int getValidMenuChoice() {
    char input[100];
    char *endptr;
    int choice;
    
    while (1) {
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input! Please try again.\n");
            printf("Enter your choice: ");
            continue;
        }
        
        removeNewline(input);
        
        // Check if input is empty
        if (isEmptyOrWhitespace(input)) {
            printf("Error: Input cannot be empty! Please enter a choice.\n");
            printf("Enter your choice: ");
            continue;
        }
        
        // Try to convert to integer
        choice = (int)strtol(input, &endptr, 10);
        
        // Check if conversion was successful
        if (*endptr != '\0' && !isspace((unsigned char)*endptr)) {
            printf("Invalid input! Please enter a number.\n");
            printf("Enter your choice: ");
            continue;
        }
        
        return choice;
    }
}

// Main menu
void menu() {
    char filePath[256];
    getDataFilePath(filePath);

    int choice;
    while (1) {
        system("cls");
        printf("+========================================+\n");
        printf("|      STUDENT MANAGEMENT SYSTEM         |\n");
        printf("+========================================+\n");
        printf("| 1. Add Student                         |\n");
        printf("| 2. Display All Students                |\n");
        printf("| 3. Search Student                      |\n");
        printf("| 4. Update Student                      |\n");
        printf("| 5. Delete Student                      |\n");
        printf("| 6. Delete All Students                 |\n");
        printf("| 0. Exit                                |\n");
        printf("+========================================+\n");
        printf("|           (c) VoldRax                  |\n");
        printf("+========================================+\n");
        printf("Enter your choice: ");

        choice = getValidMenuChoice();
        system("cls");

        switch (choice) {
            case 1:
                printHeader("ADD STUDENT");
                addStudent(filePath);
                pressAnyKey();
                break;
            case 2:
                printHeader("ALL STUDENTS");
                displayAllStudents(filePath);
                pressAnyKey();
                break;
            case 3:
                printHeader("SEARCH STUDENT");
                searchStudent(filePath);
                pressAnyKey();
                break;
            case 4:
                printHeader("UPDATE STUDENT");
                updateStudent(filePath);
                pressAnyKey();
                break;
            case 5:
                printHeader("DELETE STUDENT");
                deleteStudent(filePath);
                pressAnyKey();
                break;
            case 6:
                printHeader("DELETE ALL STUDENTS");
                deleteAllStudents(filePath);
                pressAnyKey();
                break;
            case 0:
                printf("\nExiting program. Goodbye!\n");
                return;
            default:
                printf("\nInvalid choice! Try again.\n");
                pressAnyKey();
                break;
        }
    }
}

int main(void) {
    menu();
    return 0;
}