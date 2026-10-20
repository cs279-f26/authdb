# authdb

The staff directory behind our internal tools. It answers "who is this
person, and what may they do", so services can check a role without each
keeping its own copy of the staff list. Every member also has an API token,
which only the directory administrators may read.

```
$ ./authdb --db directory.db
authdb ready
ROSTER
OK dana engineer
OK mel support
OK robin admin
WHOIS dana
OK dana engineer
LOOKUP Dana
OK dana engineer
TOKEN dana
ERR administrators only
```

## Commands

| Command | Effect |
|---|---|
| `ROSTER` | every member, with their role |
| `WHOIS <name>` | one member, matched exactly |
| `LOOKUP <name>` | one member, matched without regard to case |
| `TOKEN <name>` | a member's API token (administrators only, `--admin`) |
| `QUIT` | ends the session |

Names are up to 63 characters. Without `--db` the directory is in memory,
seeded with a few members.

## Building

Needs SQLite 3 (`libsqlite3-dev` on Debian and Ubuntu). `make` builds
`./authdb`; `make test` runs the tests.
