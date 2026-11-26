#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>

#define MAX_STUDENTS 200
#define NAME_LEN 60
#define DEPT_LEN 40
#define ID_LEN 20
#define FILE_PATH "data/students.dat"

/* Store a student's identity, academic information, and attendance totals. */
typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    char department[DEPT_LEN];
    int semester;
    float marks;
    int attendance_total;
    int attendance_present;
} Student;

extern Student students[MAX_STUDENTS];
extern int studentCount;

/* Input, Validation & UI Helpers (utils.c) */
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
int validName(const char *s);
int validID(const char *s);
int validDept(const char *s);
void printBanner(const char *title);

/* Student CRUD (student.c) */
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

/* Marks & Results (result.c) */
void enterMarks(void);
void showResults(void);

/* Attendance (attendance.c) */
void enterAttendance(void);
void attendanceReport(void);

/* Reports & Analytics (report.c) */
void showMeritList(void);
void showStatistics(void);

/* File I/O (fileio.c) */
void loadRecords(void);
void saveRecords(void);
void backupRecords(void);
void exportCSV(void);

/* Authentication (auth.c) */
void adminLogin(void);

#endif
