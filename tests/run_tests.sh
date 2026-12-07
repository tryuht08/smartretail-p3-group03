#!/usr/bin/env bash
# T12 - SmartRetail P3 integrated tests. Run: bash tests/run_tests.sh
# Reads ONLY the current repo's src/main.cpp, data/*, tests/test_cases.md.
# Creates test logs and updates Actual / Pass-Fail, never edits Expected or source CSV.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT" || exit 2
LOG="tests/results"
mkdir -p "$LOG" bin

if [ ! -f src/main.cpp ] || [ ! -f tests/test_cases.md ]; then
    echo 'ERROR: run from a SmartRetail repo with src/main.cpp and tests/test_cases.md.' >&2
    exit 2
fi
for folder in data/sample data/full data/edge/dirty data/edge/empty; do
    for csv in products.csv customer_events.csv identity_links.csv transactions.csv; do
        if [ ! -f "$folder/$csv" ]; then
            echo "ERROR: missing $folder/$csv" >&2
            exit 2
        fi
    done
done

EXT=''
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) EXT='.exe';; esac
APP="bin/p3${EXT}"
COMMIT="$(git rev-parse --short HEAD 2>/dev/null || echo not-in-git)"
printf '%s\n' "$COMMIT" > "$LOG/tested_commit.txt"
echo "T12: testing src/main.cpp at git commit $COMMIT"

if ! g++ -std=c++17 -Wall -Wextra src/main.cpp -o "$APP" >"$LOG/build.stdout.txt" 2>"$LOG/build.stderr.txt"; then
    echo 'FAIL: C++ compilation error; see tests/results/build.stderr.txt' >&2
    cat "$LOG/build.stderr.txt" >&2
    exit 2
fi
if [ -s "$LOG/build.stderr.txt" ]; then
    echo 'FAIL: compilation warnings detected; -Wall -Wextra must be clean.' >&2
    cat "$LOG/build.stderr.txt" >&2
    exit 2
fi
echo 'Build: PASS (0 errors, 0 warnings)'

run() {
    local label="$1"; shift
    echo "Running $label: $APP $*"
    "$ROOT/$APP" "$@" >"$LOG/${label}.out" 2>"$LOG/${label}.err"
    local exit_code=$?
    printf '%s\n' "$exit_code" >"$LOG/${label}.rc"
    echo "  exit=$exit_code"
}
run sample data/sample
run full data/full
run anon9100 data/full ANON-9100 3
run dirty data/edge/dirty
run dirty_x1 data/edge/dirty X1 3
run empty data/edge/empty
run unknown data/sample UNKNOWN

# TC06 uses a dedicated test on real full CSV data, without changing CSV files.
# The harness exercises GUEST preference inference even when no GUEST links
# exist in the real identity_links.csv.
if g++ -std=c++17 -Wall -Wextra tests/test_guest_inference.cpp -o "bin/t12_guest${EXT}" \
        >"$LOG/guest.build.out" 2>"$LOG/guest.build.err" &&
   [ ! -s "$LOG/guest.build.err" ]; then
    "$ROOT/bin/t12_guest${EXT}" >"$LOG/guest.out" 2>"$LOG/guest.err"
    printf '%s\n' "$?" >"$LOG/guest.rc"
else
    printf '%s\n' '2' >"$LOG/guest.rc"
    echo 'WARNING: isolated GUEST test compile failed; review guest.build.err.' >&2
fi

# If execution was blocked (e.g., Smart App Control), do not overwrite Pending
# with misleading test results. Require actual program output from all datasets.
if ! grep -Fq 'IDENTITY MATCHING' "$LOG/sample.out" ||
   ! grep -Fq 'IDENTITY MATCHING' "$LOG/full.out" ||
   ! grep -Fq 'IDENTITY MATCHING' "$LOG/dirty.out" ||
   ! grep -Fq 'IDENTITY MATCHING' "$LOG/empty.out"; then
    echo 'ERROR: executable did not produce normal output on all four datasets.' >&2
    echo 'Actual/Pass-Fail NOT changed. See tests/results/*.err.' >&2
    exit 2
fi

rc0() { [ "$(cat "$LOG/$1.rc")" = '0' ]; }
contains() { grep -Fq -- "$2" "$LOG/$1.out"; }
warning_count() { grep -c '^WARNING:' "$LOG/$1.err" || true; }
# Limit output to one session when checking Top-K and inferred preferences.
report() {
    awk -v id="$2" '
        /^SESSION / { active = ($2 == id) }
        active {print}
    ' "$LOG/$1.out"
}
# Inspect the actual numbered recommendation lines in the targeted report.
top_line() { report "$1" "$2" | grep -E '^[1-9][0-9]*[.] ' | sed -n "${3}p"; }

SUMMARY="$LOG/summary.tsv"
printf 'ID\tActual\tPass/Fail\n' > "$SUMMARY"
record() {
    local id="$1" message="$2" status="$3"
    message="${message//$'\t'/ }"; message="${message//|//}"
    printf '%s\t%s\t%s\n' "$id" "$message" "$status" >> "$SUMMARY"
    printf '%-5s %-7s %s\n' "$id" "$status" "$message"
}

# TC01: compare important data and all four sessions against expected/TC01.txt.
# Session lists have 2 or 3 products depending on budget.
if rc0 sample &&
   contains sample 'Loaded: 8 products, 21 events (4 sessions), 2 links, 5 transactions' &&
   contains sample 'Identity match rate: 50.00%' &&
   report sample ANON-8821 | grep -Fq 'BRANCH (a)' ; then
    tc01base=1
else
    tc01base=0
fi
if [ "$tc01base" = 1 ] &&
   report sample ANON-8822 | grep -Fq 'BRANCH (b)' &&
   report sample ANON-8823 | grep -Fq 'BRANCH (a)' &&
   report sample ANON-8824 | grep -Fq 'BRANCH (b)' &&
   report sample ANON-8821 | grep -Fq 'budget = 2,280,000' &&
   report sample ANON-8822 | grep -Fq 'budget = 4,200,000' &&
   report sample ANON-8823 | grep -Fq 'budget = 4,308,000' &&
   report sample ANON-8824 | grep -Fq 'budget = 2,800,000' &&
   top_line sample ANON-8821 1 | grep -Eq '^1[.] P005.*6/10' &&
   top_line sample ANON-8821 2 | grep -Eq '^2[.] P006.*3/10' &&
   top_line sample ANON-8822 1 | grep -Eq '^1[.] P002.*8/10' &&
   top_line sample ANON-8822 2 | grep -Eq '^2[.] P006.*8/10' &&
   top_line sample ANON-8822 3 | grep -Eq '^3[.] P003.*5/10' &&
   top_line sample ANON-8823 1 | grep -Eq '^1[.] P003.*8/10' &&
   top_line sample ANON-8823 2 | grep -Eq '^2[.] P001.*8/10' &&
   top_line sample ANON-8823 3 | grep -Eq '^3[.] P005.*8/10' &&
   top_line sample ANON-8824 1 | grep -Eq '^1[.] P007.*6/10' &&
   top_line sample ANON-8824 2 | grep -Eq '^2[.] P005.*5/10' &&
   top_line sample ANON-8824 3 | grep -Eq '^3[.] P006.*5/10' &&
   report sample ANON-8821 | grep -Fq 'Excluded (over budget): 6 products (P001, P002, P003, P004, P007, P008)' &&
   report sample ANON-8822 | grep -Fq 'Excluded (over budget): 1 products (P008)' &&
   report sample ANON-8823 | grep -Fq 'Excluded (over budget): 1 products (P008)' &&
   report sample ANON-8824 | grep -Fq 'Excluded (over budget): 5 products (P001, P002, P003, P004, P008)'; then
    record TC01 'Sample: 8 products, 21 events, 4 sessions, 2 links; four branches/budgets/Top-K lists matched T11' PASS
else
    record TC01 'Sample identity and/or expected session branches, budgets or Top-K differed (see sample.out)' FAIL
fi

if rc0 full && contains full 'Total sessions: 120' && contains full 'Linked sessions: 48' && contains full 'Identity match rate: 40.00%'; then
    record TC02 'Full: 120 sessions, 48 links, 40.00% identity rate' PASS
else
    record TC02 'Full: expected identity counts/rate not confirmed' FAIL
fi

if rc0 anon9100 && report anon9100 ANON-9100 | grep -Fq 'BRANCH (b)' &&
   report anon9100 ANON-9100 | grep -Fq 'C081' &&
   report anon9100 ANON-9100 | grep -Fq 'category = Running Shoes' &&
   report anon9100 ANON-9100 | grep -Fq 'brand = Asics' &&
   report anon9100 ANON-9100 | grep -Fq 'budget = 4,300,000'; then
    record TC03 'ANON-9100: C081, branch b, Running Shoes, Asics, 4,300,000 VND' PASS
else
    record TC03 'ANON-9100: branch b/customer/preference/budget differs' FAIL
fi

fullwarn=$(warning_count full)
dirtywarn=$(warning_count dirty)
if rc0 full && rc0 dirty && [ "$fullwarn" -gt 0 ] && [ "$dirtywarn" -gt 0 ] && contains dirty 'Loaded: 1 products'; then
    record TC04 "Malformed rows skipped; warning counts full=$fullwarn, dirty=$dirtywarn; valid dirty product loaded" PASS
else
    record TC04 "Unexpected warning/valid-row behavior: full=$fullwarn dirty=$dirtywarn" FAIL
fi

if rc0 empty && contains empty 'Total sessions: 0' && contains empty 'Linked sessions: 0' && contains empty 'Identity match rate: 0.00%'; then
    record TC05 'Empty: 0 sessions, 0 links, 0.00% identity rate, exit 0' PASS
else
    record TC05 'Empty data did not produce expected zero-count identity report' FAIL
fi

if rc0 full && contains full 'ANON-8821 -> C001' &&
   ! contains full 'ANON-8821 -> C077' &&
   [ "$(cat "$LOG/guest.rc")" = '0' ] &&
   grep -Fq 'PASS: GUEST transactions ignored' "$LOG/guest.out"; then
    record TC06 'First C001 link kept; GUEST purchases ignored in isolated branch b/c test' PASS
else
    record TC06 'First-link and/or GUEST preference inference test not confirmed (see guest logs)' FAIL
fi

if rc0 anon9100 &&
   top_line anon9100 ANON-9100 1 | grep -Eq '^1[.] P039.*8/10' &&
   top_line anon9100 ANON-9100 2 | grep -Eq '^2[.] P009.*8/10' &&
   top_line anon9100 ANON-9100 3 | grep -Eq '^3[.] P010.*8/10' &&
   report anon9100 ANON-9100 | grep -Fq 'Excluded (over budget): 4 products'; then
    record TC07 'Top-3 P039, P009, P010 (8/10); 4 over-budget products excluded' PASS
else
    record TC07 'ANON-9100 Top-3 ranking/scores or hard budget filter differed' FAIL
fi

# Ensure the price in original CSV equals the budget and that P010 is eligible.
p010price=$(awk -F, '$1=="P010"{print $5; exit}' data/full/products.csv)
if [ "$p010price" = '4300000' ] &&
   top_line anon9100 ANON-9100 3 | grep -Eq '^3[.] P010.*8/10'; then
    record TC08 'P010 price=4,300,000 exactly equals budget; retained in Top-3' PASS
else
    record TC08 'P010 budget-boundary eligibility not confirmed' FAIL
fi

if rc0 dirty_x1 && report dirty_x1 X1 | grep -Fq 'BRANCH (c)' &&
   report dirty_x1 X1 | grep -Fq 'category = (none)' &&
   report dirty_x1 X1 | grep -Fq 'brand = (none)' &&
   report dirty_x1 X1 | grep -Fq 'budget = 3,590,000' &&
   top_line dirty_x1 X1 1 | grep -Eq '^1[.] P001.*2/10'; then
    record TC09 'X1 branch c; empty preferences; 3,590,000 VND; P001 score 2/10' PASS
else
    record TC09 'X1 branch c / default budget / P001 score differed' FAIL
fi

if rc0 unknown && contains unknown 'Session not found: UNKNOWN'; then
    record TC10 'UNKNOWN session: clear not-found message; exit 0; no crash' PASS
else
    record TC10 'UNKNOWN session: expected message or exit status not confirmed' FAIL
fi

# Only update 2 known cells in each existing TC row; never alter Expected.
# The runner cannot infer true test outcomes if execution failed; this block
# executes only after the above build/run-output validation.
awk -F '\t' 'FNR==NR {if (FNR>1) {actual[$1]=$2; status[$1]=$3} next}
    /^\|[[:space:]]*TC[0-9]+[[:space:]]*\|/ {
        n=split($0,c,"|")
        id=c[2]; gsub(/^[[:space:]]+|[[:space:]]+$/,"",id)
        if (id in actual && n>=7) {
            c[6]=" " actual[id] " "; c[7]=" " status[id] " "
            line=c[1]; for(i=2;i<=n;i++) line=line "|" c[i]
            print line; next
        }
    }
    {print}
' "$SUMMARY" tests/test_cases.md >"$LOG/test_cases.updated.md"
cp "$LOG/test_cases.updated.md" tests/test_cases.md

echo
printf 'T12 result counts: '
awk -F '\t' 'NR>1{c[$3]++} END{printf "PASS=%d FAIL=%d REVIEW=%d\n",c["PASS"],c["FAIL"],c["REVIEW"]}' "$SUMMARY"
echo "Updated: tests/test_cases.md; logs: $LOG/"
if grep -Eq $'\tFAIL$' "$SUMMARY"; then exit 1; fi
exit 0
