#!/bin/sh
# End-to-end tests for 'bip39 -c' with the mnemonic piped into stdin.
# Usage: check-cli.sh path/to/bip39

set -u
bip39=$1
failures=0
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT

about='abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about'
zeros='abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon'

# run INPUT ARGS...: pipe INPUT (no newline added) into bip39 ARGS, leaving
# stdout in $tmp/out, stderr in $tmp/err, and the exit status in $status
run() {
    input=$1
    shift
    printf '%s' "$input" | "$bip39" "$@" >"$tmp/out" 2>"$tmp/err"
    status=$?
}

fail() {
    echo "FAIL: $1 (status $status)" >&2
    echo "  stdout: $(cat "$tmp/out")" >&2
    echo "  stderr: $(cat "$tmp/err")" >&2
    failures=$((failures + 1))
}

# expect STATUS STDOUT STDERR NAME
expect() {
    [ "$status" -eq "$1" ] && [ "$(cat "$tmp/out")" = "$2" ] \
        && [ "$(cat "$tmp/err")" = "$3" ] || fail "$4"
}

run "$about" -c
expect 0 'valid (en)' '' 'valid phrase'

run "$about
" -c
expect 0 'valid (en)' '' 'valid phrase with a newline'

run "$about
not part of the phrase" -c
expect 0 'valid (en)' '' 'only the first line is read'

run "$about" -c -l en
expect 0 'valid (en)' '' 'valid phrase with -l'

run "$about" -c -l ja
expect 1 '' 'bip39: word 1 is not in the wordlist' 'wrong language'

run "$zeros" -c -l en
expect 1 '' 'bip39: bad checksum' 'bad checksum'

run 'abandon about' -c
expect 1 '' 'bip39: wrong number of words (2)' 'word count'

run "$(printf 'abandon \377')" -c
expect 1 '' 'bip39: input is not valid UTF-8' 'invalid UTF-8'

run "$(head -c 5000 /dev/zero | tr '\0' a)" -c
expect 1 '' 'bip39: input too long' 'input too long'

run "$about" -c -b 256
[ "$status" -eq 1 ] || fail '-c with -b'

run "$about" -c -n
[ "$status" -eq 1 ] || fail '-c with -n'

if [ "$failures" -ne 0 ]; then
    echo "$failures check-cli test(s) failed" >&2
    exit 1
fi
echo 'all check-cli tests passed'
