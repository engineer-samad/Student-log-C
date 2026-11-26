#include "common.h"
#include <stdio.h>

#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0755)
#endif

/* Create the data directory if it does not already exist. */
static void ensureDataDir(void) {
    MAKE_DIR("data");
}

/* Persist the student count and all student records to the binary data file. */
void saveRecords(void) {
    FILE *f;
    ensureDataDir();
    f = fopen(FILE_PATH, "wb");
    if (!f) {
        puts("  [!] Save failed. Could not open data/students.dat.");
        return;
    }
    if (fwrite(&studentCount, sizeof studentCount, 1, f) != 1 ||
        (studentCount && fwrite(students, sizeof(Student), (size_t)studentCount, f) != (size_t)studentCount)) {
        puts("  [!] Error writing records.");
    }
    fclose(f);
}

/* Load validated student records from the binary data file. */
void loadRecords(void) {
    FILE *f;
    int n;
    ensureDataDir();
    f = fopen(FILE_PATH, "rb");
    if (!f) {
        studentCount = 0;
        return;
    }
    if (fread(&n, sizeof n, 1, f) != 1 || n < 0 || n > MAX_STUDENTS ||
        (n && fread(students, sizeof(Student), (size_t)n, f) != (size_t)n)) {
        studentCount = 0;
        puts("  [!] Invalid or incomplete data file; starting empty.");
    } else {
        studentCount = n;
    }
    fclose(f);
}

/* Create a binary backup of the saved student records. */
void backupRecords(void) {
    FILE *a = fopen(FILE_PATH, "rb"), *b;
    int c;
    printBanner("BACKUP RECORDS");
    if (!a) {
        puts("  [!] No saved data to back up.");
        return;
    }
    b = fopen("data/students_backup.dat", "wb");
    if (!b) {
        fclose(a);
        puts("  [!] Backup could not be created.");
        return;
    }
    while ((c = fgetc(a)) != EOF) fputc(c, b);
    fclose(a);
    fclose(b);
    puts("  [OK] Backup saved to data/students_backup.dat.");
}

/* Export all student records as a CSV file. */
void exportCSV(void) {
    FILE *f;
    int i;
    printBanner("EXPORT TO CSV");
    ensureDataDir();
    f = fopen("data/students.csv", "w");
    if (!f) {
        puts("  [!] Could not create CSV.");
        return;
    }
    fprintf(f, "ID,Name,Department,Semester,Marks,Attendance Present,Attendance Total\n");
    for (i = 0; i < studentCount; i++) {
        fprintf(f, "%s,\"%s\",\"%s\",%d,%.2f,%d,%d\n",
                students[i].id, students[i].name, students[i].department,
                students[i].semester, students[i].marks,
                students[i].attendance_present, students[i].attendance_total);
    }
    fclose(f);
    puts("  [OK] CSV exported to data/students.csv.");
}
