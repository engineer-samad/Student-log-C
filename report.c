#include "common.h"

/* Sort a copy of the students by descending marks and display the merit list. */
void showMeritList(void) {
    Student a[MAX_STUDENTS], t;
    int i, j;
    printBanner("MERIT LIST (RANKED BY MARKS)");
    if (!studentCount) {
        puts("  No records available.");
        return;
    }
    for (i = 0; i < studentCount; i++) a[i] = students[i];
    for (i = 0; i < studentCount; i++) {
        for (j = i + 1; j < studentCount; j++) {
            if (a[j].marks > a[i].marks) {
                t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }
    }
    puts("+------+-----------------+---------------------------+-----------------+--------+");
    printf("| %-4s | %-15s | %-25s | %-15s | %-6s |\n",
           "RANK", "ID", "NAME", "DEPARTMENT", "MARKS");
    puts("+------+-----------------+---------------------------+-----------------+--------+");
    for (i = 0; i < studentCount; i++) {
        printf("| %-4d | %-15.15s | %-25.25s | %-15.15s | %6.2f |\n",
               i + 1, a[i].id, a[i].name, a[i].department, a[i].marks);
    }
    puts("+------+-----------------+---------------------------+-----------------+--------+");
}

/* Calculate and display aggregate class performance statistics. */
void showStatistics(void) {
    int i, pass = 0;
    float sum = 0.0f, high = 0.0f, low = 100.0f;
    printBanner("CLASS STATISTICS");
    if (!studentCount) {
        puts("  No records available.");
        return;
    }
    for (i = 0; i < studentCount; i++) {
        float m = students[i].marks;
        sum += m;
        if (m >= 50.0f) pass++;
        if (m > high) high = m;
        if (m < low) low = m;
    }
    puts("+----------------------------------------------------------+");
    printf("| Total Students : %-39d |\n", studentCount);
    printf("| Class Average  : %-39.2f |\n", sum / studentCount);
    printf("| Highest Marks  : %-39.2f |\n", high);
    printf("| Lowest Marks   : %-39.2f |\n", low);
    printf("| Passed (>=50)  : %-39d |\n", pass);
    printf("| Failed (<50)   : %-39d |\n", studentCount - pass);
    puts("+----------------------------------------------------------+");
}
