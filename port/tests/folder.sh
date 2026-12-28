#!/bin/sh
# rorpc --folder DIR, the start of a PS Vita: what lies in the folder and what the
# plain screen says about it (it is also in messages.txt).
#   port/tests/folder.sh build/port/rorpc [DISC.iso]
# With your own disc's image it also starts the game from it, alone and beside others.
# ($ROR_RUN goes before the program, such as "qemu-arm -L /usr/arm-linux-gnueabihf")
set -u
exe=$(cd "$(dirname "${1:?usage: folder.sh RORPC [DISC.iso]}")" && pwd)/$(basename "$1")
disc=${2:+$(cd "$(dirname "$2")" && pwd)/$(basename "$2")}
dir=$(mktemp -d) && cd "$dir" || exit 1
trap 'rm -rf "$dir"' EXIT
export SDL_VIDEODRIVER=dummy LC_ALL=C LANGUAGE= LANG=C
mkdir f
bad=0
# expect NAME EXIT_CODE BUTTONS WORDS...: runs with what is in f
expect() {
    name=$1 want=$2 press=$3
    shift 3
    ROR_SCREEN_PRESS=$press ${ROR_RUN:-} "$exe" --folder f >out.txt 2>&1
    code=$?
    wrong=
    [ $code -eq "$want" ] || wrong="exit code $code"
    for words; do
        grep -qF -- "$words" f/messages.txt || wrong="$wrong; not in messages.txt: $words"
    done
    if [ -z "$wrong" ]; then
        echo "ok     $name"
    else
        echo "WRONG  $name: $wrong"
        tail -8 f/messages.txt
        bad=1
    fi
}
echo "--headless" >f/options.txt
expect "an empty folder" 2 "o" "step 1 of 13" "There is no disc image" "exit 2: no disc image in f"
expect "looks again" 2 "x,o" "There is no disc image"
[ "$(grep -c 'There is no disc image' f/messages.txt)" -eq 2 ] || { echo "WRONG  it looked once"; bad=1; }
[ -s f/messages-1.txt ] || { echo "WRONG  the messages of the run before are lost"; bad=1; }
echo "nothing" >"f/a disc.iso"
expect "a file that is no disc" 2 "o" "a disc.iso: That is not the image of a Rule of Rose disc."
printf 'CISO0123456789abcdef' >f/b.ISO
expect "two files, one compressed" 2 "o" "a disc.iso: That is not" "b.ISO: That file is compressed."
rm f/*.iso f/*.ISO
printf -- '--headless\n--nonsense\n' >f/options.txt
expect "an unknown option" 2 "x" "unknown option --nonsense" "Rule of Rose stopped"
printf -- '--headless\n--iso gone.iso\n' >f/options.txt
expect "an image that is named and not there" 6 "x" "step 3 of 13" "cannot open gone.iso" "Rule of Rose stopped"
grep -q "step 4" f/messages.txt && { echo "WRONG  a step after the last one"; bad=1; }
if [ -n "$disc" ]; then
    printf -- '--headless\n--fast\n--quiet-stubs\n--frames 120\n' >f/options.txt
    ln -s "$disc" f/game.iso
    expect "the disc alone" 0 "" "disc image game.iso: right" "disc: ISO 9660 image game.iso" "step 11 of 13"
    # A window that nobody sees: the picture gets there.
    printf -- '--fast\n--quiet-stubs\n--frames 120\n' >f/options.txt
    expect "its first picture" 0 "" "step 12 of 13" "step 13 of 13"
    printf -- '--headless\n--fast\n--quiet-stubs\n--frames 120\n' >f/options.txt
    echo "nothing" >f/a.iso
    expect "the disc and something else: no question" 0 "" "a.iso: That is not" "disc: ISO 9660 image game.iso"
    ln -s "$disc" "f/the same.iso"
    expect "two discs: the second" 0 "down,x" "several images" "disc: ISO 9660 image the same.iso"
    expect "two discs: neither" 2 "o" "several images" "no disc image was chosen"
    rm f/*.iso
    head -c 200000000 "$disc" >f/half.iso
    expect "a copy cut short" 2 "o" "half.iso: That copy is not complete"
fi
[ $bad -eq 0 ] && echo "folder: OK"
exit $bad
