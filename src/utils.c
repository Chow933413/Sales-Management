#include <stdio.h>
#include <string.h>
#include <time.h>
#include "utils.h"

int get_input(const char *prompt, char *buffer, size_t size) {
    if (buffer == NULL || size == 0) { return 0; }

    if (prompt != NULL) { printf("%s", prompt); }

    if (fgets(buffer, size, stdin) == NULL) { return 0; }

    // check is '\n' is in the buffer
    char *newline = strchr(buffer, '\n');

    if (newline != NULL) { *newline = '\0'; }
    else {

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }

    return 1;
}

void get_today_date(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "Y%m%d", t);
}