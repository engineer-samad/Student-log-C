#include "common.h"
#include <string.h>

/* Find a student by ID and return its array index, or -1 if absent. */
static int findID(const char *id) {
    int i;
    for (i = 0; i < studentCount; ++i) {
        if (!strcmp(students[i].id, id)) return i;
    }
    return -1;
}

/* Prompt until a unique, valid student ID is entered. */
static void getID(char *id, int size) {
    for (;;) {
        readLine("  Student ID (e.g. CS-XXXXX): ", id, size);
        if (!validID(id)) {
            puts("  [!] Invalid ID. Use letters, numbers, or hyphens only.");
        } else if (findID(id) >= 0) {
            puts("  [!] Student ID already exists.");
        } else {
            break;
        }
    }
}

/* Prompt until a valid student name is entered. */
static void getName(char *name, int size) {
    do {
        readLine("  Student Name: ", name, size);
        if (!validName(name)) {
            puts("  [!] Use letters, spaces, hyphens, or apostrophes only.");
        }
    } while (!validName(name));
}

/* Prompt until a valid department name is entered. */
static void getDept(char *dept, int size) {
    do {
        readLine("  Department (e.g. CIS/SE/XX): ", dept, size);
        if (!validDept(dept)) {
            puts("  [!] Use letters, spaces, '-', or '&' only.");
        }
    } while (!validDept(dept));
}

/* Add a new student record and save the updated records. */
void addStudent(void) {
    Student s;
    printBanner("ADD NEW STUDENT");
    if (studentCount == MAX_STUDENTS) {
        puts("  [!] Student list is full.");
        return;
    }
    getID(s.id, sizeof s.id);
    getName(s.name, sizeof s.name);
    getDept(s.department, sizeof s.department);
    s.semester = readInt("  Semester (1-8): ", 1, 8);
    s.marks = 0.0f;
    s.attendance_total = 0;
    s.attendance_present = 0;

    students[studentCount++] = s;
    saveRecords();
    puts("  [OK] Student added successfully.");
}

/* Display all student records in tabular form. */
void displayStudents(void) {
    int i;
    printBanner("ALL STUDENT RECORDS");
    if (!studentCount) {
        puts("  No student records found.");
        return;
    }
    puts("+-----------------+---------------------------+---------------------------+----------+");
    printf("| %-15s | %-25s | %-25s | %-8s |\n", "ID", "NAME", "DEPARTMENT", "SEMESTER");
    puts("+-----------------+---------------------------+---------------------------+----------+");
    for (i = 0; i < studentCount; i++) {
        printf("| %-15.15s | %-25.25s | %-25.25s | %-8d |\n",
               students[i].id, students[i].name, students[i].department, students[i].semester);
    }
    puts("+-----------------+---------------------------+---------------------------+----------+");
    printf("  Total Students: %d\n", studentCount);
}

/* Search for a student and display their current details. */
void searchStudent(void) {
    char id[ID_LEN], attStr[44];
    int i;
    float att;
    printBanner("SEARCH STUDENT");
    readLine("  Enter Student ID: ", id, sizeof id);
    i = findID(id);
    if (i < 0) {
        puts("  [!] Student not found.");
        return;
    }
    att = students[i].attendance_total
              ? 100.0f * students[i].attendance_present / students[i].attendance_total
              : 0.0f;
    snprintf(attStr, sizeof attStr, "%d / %d (%.1f%%)",
             students[i].attendance_present, students[i].attendance_total, att);

    puts("+----------------------------------------------------------+");
    printf("| ID         : %-43s |\n", students[i].id);
    printf("| Name       : %-43s |\n", students[i].name);
    printf("| Department : %-43s |\n", students[i].department);
    printf("| Semester   : %-43d |\n", students[i].semester);
    printf("| Marks      : %-43.2f |\n", students[i].marks);
    printf("| Attendance : %-43s |\n", attStr);
    puts("+----------------------------------------------------------+");
}

/* Update a student's name, department, and semester. */
void updateStudent(void) {
    char id[ID_LEN], name[NAME_LEN], dept[DEPT_LEN];
    int i, sem;
    printBanner("UPDATE STUDENT");
    readLine("  Enter Student ID to update: ", id, sizeof id);
    i = findID(id);
    if (i < 0) {
        puts("  [!] Student not found.");
        return;
    }
    getName(name, sizeof name);
    getDept(dept, sizeof dept);
    sem = readInt("  New Semester (1-8): ", 1, 8);

    strcpy(students[i].name, name);
    strcpy(students[i].department, dept);
    students[i].semester = sem;
    saveRecords();
    puts("  [OK] Student updated successfully.");
}

/* Delete a student and shift subsequent records into the removed position. */
void deleteStudent(void) {
    char id[ID_LEN];
    int i, j;
    printBanner("DELETE STUDENT");
    readLine("  Enter Student ID to delete: ", id, sizeof id);
    i = findID(id);
    if (i < 0) {
        puts("  [!] Student not found.");
        return;
    }
    for (j = i; j < studentCount - 1; j++) {
        students[j] = students[j + 1];
    }
    studentCount--;
    saveRecords();
    puts("  [OK] Student deleted successfully.");
}
