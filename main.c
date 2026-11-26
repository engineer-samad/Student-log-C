#include "common.h"
#include <stdio.h>

/* Present the main menu and dispatch the selected operation. */
static void menu(void) {
    int c;
    do {
        printBanner("STUDENT RECORD MANAGEMENT SYSTEM");
        puts("|  1. Add Student                                          |");
        puts("|  2. Display All Students                                 |");
        puts("|  3. Search Student                                       |");
        puts("|  4. Update Student                                       |");
        puts("|  5. Delete Student                                       |");
        puts("|  6. Enter Marks                                          |");
        puts("|  7. Show Results & GPA                                   |");
        puts("|  8. Enter Attendance                                     |");
        puts("|  9. Attendance Report                                    |");
        puts("| 10. Merit List                                           |");
        puts("| 11. Class Statistics                                     |");
        puts("| 12. Backup Records                                       |");
        puts("| 13. Export to CSV                                        |");
        puts("|  0. Save & Exit                                          |");
        puts("+----------------------------------------------------------+");

        c = readInt("  Select option (0-13): ", 0, 13);
        switch (c) {
            case 1:  addStudent();       break;
            case 2:  displayStudents();  break;
            case 3:  searchStudent();    break;
            case 4:  updateStudent();    break;
            case 5:  deleteStudent();    break;
            case 6:  enterMarks();       break;
            case 7:  showResults();      break;
            case 8:  enterAttendance();  break;
            case 9:  attendanceReport(); break;
            case 10: showMeritList();    break;
            case 11: showStatistics();   break;
            case 12: backupRecords();    break;
            case 13: exportCSV();        break;
            case 0:
                saveRecords();
                puts("\n  [OK] Records saved. Goodbye!");
                break;
        }
    } while (c != 0);
}

/* Load persisted records, authenticate the administrator, and run the menu. */
int main(void) {
    loadRecords();
    adminLogin();
    menu();
    return 0;
}
