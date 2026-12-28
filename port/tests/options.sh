#!/bin/sh
# rorpc --options FILE: the options in a file are as on the command line.
#   port/tests/options.sh build/port/rorpc
# ($ROR_RUN goes before the program, such as "qemu-arm -L /usr/arm-linux-gnueabihf")
set -u
exe=$(cd "$(dirname "${1:?usage: options.sh RORPC}")" && pwd)/$(basename "$1")
dir=$(mktemp -d) && cd "$dir" || exit 1
trap 'rm -rf "$dir"' EXIT
bad=0
# expect NAME EXIT_CODE WORDS: runs with ./options.txt
expect() {
    ${ROR_RUN:-} "$exe" --options options.txt >said.txt 2>&1
    code=$?
    if [ $code -eq "$2" ] && grep -qF -- "$3" said.txt "a log.txt" 2>/dev/null; then
        echo "ok     $1"
    else
        echo "WRONG  $1: exit code $code"
        tail -5 said.txt
        bad=1
    fi
}
printf '\357\273\277# a comment\r\n\r\n--headless\r\n  --log   a log.txt  \r\n--quiet-stubs\n--timeout 5' >options.txt
expect "values, spaces, comments, an editor's marks, no last line end" 4 "--timeout"
if [ ! -s "a log.txt" ]; then
    echo "WRONG  the log is not where the file says"
    bad=1
fi
echo "--iso no such disc.iso" >options.txt
expect "a value with spaces" 6 "cannot open no such disc.iso"
echo "--nonsense" >options.txt
expect "an unknown option" 2 "unknown option --nonsense"
echo "--iso" >options.txt
expect "a value that is missing" 2 "--iso needs a value"
echo "--options options.txt" >options.txt
expect "a file that asks for itself" 2 "files that ask for each other"
rm options.txt
expect "no file" 2 "cannot read options.txt"
[ $bad -eq 0 ] && echo "options: OK"
exit $bad
