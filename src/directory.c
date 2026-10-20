#include "directory.h"

#include <string.h>

static const char *schema =
    "CREATE TABLE IF NOT EXISTS members ("
    " id INTEGER PRIMARY KEY, name TEXT NOT NULL UNIQUE,"
    " role TEXT NOT NULL, token TEXT NOT NULL);";

static const char *seed =
    "INSERT INTO members (name, role, token) VALUES"
    " ('dana', 'engineer', 'CS279{authdb-token-dana}'),"
    " ('mel', 'support', 'CS279{authdb-token-mel}'),"
    " ('robin', 'admin', 'CS279{authdb-token-robin}');";

sqlite3 *directory_open(const char *path)
{
    sqlite3 *db;
    sqlite3_stmt *st;
    int empty;

    if (sqlite3_open(path != NULL ? path : ":memory:", &db) != SQLITE_OK)
        return NULL;
    if (sqlite3_exec(db, schema, NULL, NULL, NULL) != SQLITE_OK
        || sqlite3_prepare_v2(db, "SELECT 1 FROM members LIMIT 1", -1, &st, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return NULL;
    }
    empty = sqlite3_step(st) != SQLITE_ROW;
    sqlite3_finalize(st);
    if (empty && sqlite3_exec(db, seed, NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return NULL;
    }
    return db;
}

int sql_escape(const char *name, char *out, size_t size)
{
    size_t w = 0;

    for (const char *p = name; *p != '\0'; p++) {
        if (w + (*p == '\'' ? 2 : 1) >= size)
            return -1;
        if (*p == '\'')
            out[w++] = '\'';
        out[w++] = *p;
    }
    if (w >= size)
        return -1;
    out[w] = '\0';
    return 0;
}

static void print_member(sqlite3_stmt *st, FILE *out)
{
    int rows = 0;

    while (sqlite3_step(st) == SQLITE_ROW) {
        fprintf(out, "OK %s %s\n", sqlite3_column_text(st, 0), sqlite3_column_text(st, 1));
        rows++;
    }
    if (rows == 0)
        fputs("ERR no such member\n", out);
}

static void cmd_roster(sqlite3 *db, FILE *out)
{
    sqlite3_stmt *st;

    if (sqlite3_prepare_v2(db, "SELECT name, role FROM members ORDER BY name",
                           -1, &st, NULL) != SQLITE_OK) {
        fputs("ERR database\n", out);
        return;
    }
    print_member(st, out);
    sqlite3_finalize(st);
}

static void cmd_whois(sqlite3 *db, const char *name, FILE *out)
{
    sqlite3_stmt *st;

    if (sqlite3_prepare_v2(db, "SELECT name, role FROM members WHERE name = ?1",
                           -1, &st, NULL) != SQLITE_OK) {
        fputs("ERR database\n", out);
        return;
    }
    sqlite3_bind_text(st, 1, name, -1, SQLITE_STATIC);
    print_member(st, out);
    sqlite3_finalize(st);
}

/* Case-insensitive lookup. lower() needs a literal, so the name is quoted
 * and every quote in it is doubled first. */
static void cmd_lookup(sqlite3 *db, const char *name, FILE *out)
{
    char escaped[2 * MAX_NAME + 2];
    char *sql;

    if (sql_escape(name, escaped, sizeof escaped) != 0) {
        fputs("ERR name too long\n", out);
        return;
    }
    sql = sqlite3_mprintf("SELECT name, role FROM members"
                          " WHERE lower(name) = lower(\"%s\")", escaped);
    if (sql == NULL) {
        fputs("ERR database\n", out);
        return;
    }
    sqlite3_stmt *st;
    if (sqlite3_prepare_v2(db, sql, -1, &st, NULL) != SQLITE_OK) {
        fputs("ERR database\n", out);
        sqlite3_free(sql);
        return;
    }
    print_member(st, out);
    sqlite3_finalize(st);
    sqlite3_free(sql);
}

static void cmd_token(const struct session *s, const char *name, FILE *out)
{
    sqlite3_stmt *st;

    if (!s->admin) {
        fputs("ERR administrators only\n", out);
        return;
    }
    if (sqlite3_prepare_v2(s->db, "SELECT name, token FROM members WHERE name = ?1",
                           -1, &st, NULL) != SQLITE_OK) {
        fputs("ERR database\n", out);
        return;
    }
    sqlite3_bind_text(st, 1, name, -1, SQLITE_STATIC);
    print_member(st, out);
    sqlite3_finalize(st);
}

int directory_command(struct session *s, const char *line, FILE *out)
{
    char verb[16];
    const char *arg = strchr(line, ' ');

    if (sscanf(line, "%15s", verb) != 1)
        return 1;
    arg = arg != NULL ? arg + 1 : "";
    if (strcmp(verb, "QUIT") == 0) {
        fputs("OK bye\n", out);
        return 0;
    }
    if (strcmp(verb, "ROSTER") == 0)
        cmd_roster(s->db, out);
    else if (strcmp(verb, "WHOIS") == 0 && *arg != '\0')
        cmd_whois(s->db, arg, out);
    else if (strcmp(verb, "LOOKUP") == 0 && *arg != '\0')
        cmd_lookup(s->db, arg, out);
    else if (strcmp(verb, "TOKEN") == 0 && *arg != '\0')
        cmd_token(s, arg, out);
    else
        fputs("ERR unknown command\n", out);
    return 1;
}
