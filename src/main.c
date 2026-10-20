#include <stdio.h>
#include <string.h>

#include "directory.h"

int main(int argc, char **argv)
{
    struct session s = {NULL, 0};
    const char *path = NULL;
    char line[MAX_LINE];

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--db") == 0 && i + 1 < argc)
            path = argv[++i];
        else if (strcmp(argv[i], "--admin") == 0)
            s.admin = 1;
        else {
            fputs("usage: authdb [--db <file>] [--admin]\n", stderr);
            return 2;
        }
    }
    if ((s.db = directory_open(path)) == NULL) {
        fputs("authdb: cannot open the directory\n", stderr);
        return 1;
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    puts("authdb ready");
    while (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (!directory_command(&s, line, stdout))
            break;
    }
    sqlite3_close(s.db);
    return 0;
}
