#include "common.h"
#include <string.h>

/* Enter and save attendance totals for one existing student. */
void enterAttendance(void) {
    char id[ID_LEN];
    int i, total, present;
    printBanner("ENTER ATTENDANCE");
    readLine("  Student ID: ", id, sizeof id);
    for (i = 0; i < studentCount && strcmp(students[i].id, id); i++) { }
    if (i == studentCount) {
        puts("  [!] Student not found.");
        return;
    }
    printf("  Student: %s (%s)\n", students[i].name, students[i].department);
    total = readInt("  Total Classes Held: ", 0, 100000);
    present = readInt("  Classes Attended:   ", 0, total);
    students[i].attendance_total = total;
    students[i].attendance_present = present;
    saveRecords();
    puts("  [OK] Attendance saved successfully.");
}

/* Display attendance percentages and shortages for all students. */
void attendanceReport(void) {
    int i;
    printBanner("ATTENDANCE REPORT (75% THRESHOLD)");
    if (!studentCount) {
        puts("  No records available.");
        return;
    }
    puts("+-----------------+---------------------------+-----------+------------+----------+");
    printf("| %-15s | %-25s | %-9s | %-10s | %-8s |\n",
           "ID", "NAME", "ATTENDED", "PERCENTAGE", "STATUS");
    puts("+-----------------+---------------------------+-----------+------------+----------+");
    for (i = 0; i < studentCount; i++) {
        float p = students[i].attendance_total
                      ? 100.0f * students[i].attendance_present / students[i].attendance_total
                      : 0.0f;
        printf("| %-15.15s | %-25.25s | %4d/%-4d | %9.1f%% | %-8s |\n",
               students[i].id, students[i].name,
               students[i].attendance_present, students[i].attendance_total,
               p, p < 75.0f ? "SHORTAGE" : "OK");
    }
    puts("+-----------------+---------------------------+-----------+------------+----------+");
}
