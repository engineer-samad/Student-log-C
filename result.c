#include "common.h"
#include <string.h>

/* Enter and save marks for one existing student. */
void enterMarks(void) {
    char id[ID_LEN];
    int i;
    printBanner("ENTER STUDENT MARKS");
    readLine("  Student ID: ", id, sizeof id);
    for (i = 0; i < studentCount && strcmp(students[i].id, id); i++) { }
    if (i == studentCount) {
        puts("  [!] Student not found.");
        return;
    }
    printf("  Student: %s (%s)\n", students[i].name, students[i].department);
    students[i].marks = readFloat("  Enter Marks (0-100): ", 0.0f, 100.0f);
    saveRecords();
    puts("  [OK] Marks saved successfully.");
}

/* Display marks, grades, GPA values, and pass status for all students. */
void showResults(void) {
    int i;
    printBanner("ACADEMIC RESULTS & GPA");
    if (!studentCount) {
        puts("  No records available.");
        return;
    }
    puts("+-----------------+---------------------------+--------+-------+------+--------+");
    printf("| %-15s | %-25s | %-6s | %-5s | %-4s | %-6s |\n",
           "ID", "NAME", "MARKS", "GRADE", "GPA", "STATUS");
    puts("+-----------------+---------------------------+--------+-------+------+--------+");
    for (i = 0; i < studentCount; i++) {
        float m = students[i].marks;
        float gpa = m / 25.0f;
        const char *grade = m >= 85 ? "A" : m >= 75 ? "B" : m >= 65 ? "C" : m >= 50 ? "D" : "F";
        printf("| %-15.15s | %-25.25s | %6.2f | %-5s | %4.2f | %-6s |\n",
               students[i].id, students[i].name, m, grade, gpa, m >= 50 ? "PASS" : "FAIL");
    }
    puts("+-----------------+---------------------------+--------+-------+------+--------+");
}
