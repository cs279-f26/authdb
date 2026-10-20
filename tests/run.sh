#!/bin/sh
# Usage: tests/run.sh ./authdb
set -u
bin=${1:-./authdb}
fail=0
check() {  # check <name> <extra args> <input lines> <expected substring>
    out=$(printf "$3" | "$bin" $2)
    case $out in
        *"$4"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$4' in: $out"; fail=1 ;;
    esac
}
deny() {   # deny <name> <extra args> <input lines> <forbidden substring>
    out=$(printf "$3" | "$bin" $2)
    case $out in
        *"$4"*) echo "FAIL $1: unexpected '$4' in: $out"; fail=1 ;;
        *) echo "PASS $1" ;;
    esac
}
check roster    '' 'ROSTER\n'                  'OK robin admin'
check whois     '' 'WHOIS dana\n'              'OK dana engineer'
check whoisnone '' 'WHOIS nobody\n'            'ERR no such member'
check lookup    '' 'LOOKUP Dana\n'             'OK dana engineer'
check lookupup  '' 'LOOKUP MEL\n'              'OK mel support'
check lookupnone '' 'LOOKUP nobody\n'          'ERR no such member'
check quoted    '' "LOOKUP o'brien\n"          'ERR no such member'
check notoken   '' 'TOKEN dana\n'              'ERR administrators only'
check token     '--admin' 'TOKEN dana\n'       'OK dana CS279{authdb-token-dana}'
check unknown   '' 'FROB x\n'                  'ERR unknown command'
check quit      '' 'QUIT\n'                    'OK bye'
deny  noleak    '' 'ROSTER\nWHOIS dana\n'      'CS279{'
exit $fail
