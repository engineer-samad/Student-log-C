#include "common.h"
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

void printBanner(const char *title) {
    printf("\n+----------------------------------------------------------+\n");
    printf("| %-56s |\n", title);
    printf("+----------------------------------------------------------+\n");
}

void readLine(const char *prompt, char *buffer, int size) {
    int ch;
    size_t n, start = 0;
    if (prompt) printf("%s", prompt);
    if (!fgets(buffer, size, stdin)) {
        buffer[0] = '\0';
        clearerr(stdin);
        return;
    }
    n = strlen(buffer);
    if (n && buffer[n - 1] == '\n') {
        buffer[n - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    /* Trim leading and trailing whitespace */
    while (buffer[start] && isspace((unsigned char)buffer[start])) start++;
    n = strlen(buffer + start);
    while (n > 0 && isspace((unsigned char)buffer[start + n - 1])) n--;
    memmove(buffer, buffer + start, n);
    buffer[n] = '\0';
}

int readInt(const char *prompt, int min, int max) {
    char line[100], extra;
    int v;
    for (;;) {
        readLine(prompt, line, sizeof line);
        if (sscanf(line, " %d %c", &v, &extra) == 1 && v >= min && v <= max) {
            return v;
        }
        printf("  [!] Invalid input. Enter a whole number (%d to %d).\n", min, max);
    }
}

float readFloat(const char *prompt, float min, float max) {
    char line[100], extra;
    float v;
    for (;;) {
        readLine(prompt, line, sizeof line);
        if (sscanf(line, " %f %c", &v, &extra) == 1 && isfinite(v) && v >= min && v <= max) {
            return v;
        }
        printf("  [!] Invalid input. Enter a number (%.2f to %.2f).\n", min, max);
    }
}

int validName(const char *s) {
    int letter = 0;
    while (*s) {
        unsigned char c = (unsigned char)*s;
        if (isalpha(c)) letter = 1;
        else if (c != ' ' && c != '-' && c != '\'') return 0;
        ++s;
    }
    return letter;
}

int validID(const char *s) {
    int alnum = 0;
    while (*s) {
        unsigned char c = (unsigned char)*s;
        if (isalnum(c)) alnum = 1;
        else if (c != '-') return 0;
        ++s;
    }
    return alnum;
}

int validDept(const char *s) {
    int letter = 0;
    while (*s) {
        unsigned char c = (unsigned char)*s;
        if (isalpha(c)) letter = 1;
        else if (c != ' ' && c != '&' && c != '-') return 0;
        ++s;
    }
    return letter;
}
