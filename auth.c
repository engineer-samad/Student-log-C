#include "common.h"
#include <stdlib.h>
#include <string.h>

/* Authenticate an administrator with a maximum of three login attempts. */
void adminLogin(void) {
    char u[40], p[40];
    int tries;
    printBanner("ADMIN LOGIN");
    for (tries = 0; tries < 3; tries++) {
        readLine("  Username: ", u, sizeof u);
        readLine("  Password: ", p, sizeof p);
        if (!strcmp(u, "admin") && !strcmp(p, "1234")) {
            puts("  [OK] Login successful.");
            return;
        }
        printf("  [!] Incorrect login (%d/3 attempts used).\n", tries + 1);
    }
    puts("  [X] Too many failed attempts. Exiting.");
    exit(0);
}
 