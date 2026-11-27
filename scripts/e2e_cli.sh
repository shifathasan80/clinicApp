#!/usr/bin/env bash
# End-to-end test: drives the real console application through stdin and checks the output.
# (Selenium automates web UIs; this app has a console UI, so the same idea is applied
#  to the CLI by scripting a complete user session.)
set -euo pipefail
APP="${1:-build/clinic_app}"
DATA="$(mktemp -d)"
trap 'rm -rf "$DATA"' EXIT

OUT="$("$APP" "$DATA" cash <<'INPUT'
1
Alice Rahman
65
01711000000
2
Dr. Karim
Cardiology
800
3
1
1
2026-12-01
10:00
3
1
1
2026-12-01
10:00
5
1
6
1
7
1
8
2026-12-01
9
0
INPUT
)"

fail=0
check() {
  if grep -qF -- "$1" <<<"$OUT"; then echo "PASS: $1"; else echo "FAIL: expected '$1'"; fail=1; fi
}
check "Patient added with ID 1"
check "Doctor added with ID 1"
check "Appointment booked with ID 1"
check "Error: Slot already booked"
check "Appointment completed"
check "total 640.00"
check "Payment successful (via cash)"
check "Total revenue (paid bills): 640.00"
check "[NOTIFY] Appointment #1 BOOKED"

# Persistence: a second run must still know the data stored by the first run.
OUT2="$("$APP" "$DATA" cash <<'INPUT'
10
11
0
INPUT
)"
if grep -q "Alice Rahman" <<<"$OUT2" && grep -q "Dr. Karim" <<<"$OUT2"; then
  echo "PASS: data persisted across restarts"
else
  echo "FAIL: data not persisted"; fail=1
fi
exit $fail
