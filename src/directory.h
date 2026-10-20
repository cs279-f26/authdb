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
/* Doubles every quote in name, so it can appear in a SQL string literal.
 * Returns 0, or -1 if the result does not fit. */
int sql_escape(const char *name, char *out, size_t size);
/* Executes one command line; returns 0 when the session should end. */
int directory_command(struct session *s, const char *line, FILE *out);

#endif
