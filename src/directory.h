#ifndef AUTHDB_DIRECTORY_H
#define AUTHDB_DIRECTORY_H

#include <sqlite3.h>
#include <stdio.h>

#define MAX_LINE 256
#define MAX_NAME 64

struct session {
    sqlite3 *db;
    int admin;
};

sqlite3 *directory_open(const char *path);
/* Executes one command line; returns 0 when the session should end. */
int directory_command(struct session *s, const char *line, FILE *out);

#endif
