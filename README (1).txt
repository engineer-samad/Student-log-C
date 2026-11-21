STUDENT RECORD MANAGEMENT SYSTEM - C

Compiler: GCC (standard C library only; no third-party libraries).
Compile from this folder:
    gcc src/*.c -Iinclude -o student_system

Windows:
    student_system.exe
Linux/macOS:
    ./student_system

Default login:
    Username: admin
    Password: 1234

Features: add/display/search/update/delete students; marks and results;
attendance and shortage report; merit list; statistics; save/load;
backup; CSV export.

The program starts with an empty student list when no data file exists.
Records are saved in data/students.dat. Delete that file to reset records.

common.h is a project header file, not an external library.
