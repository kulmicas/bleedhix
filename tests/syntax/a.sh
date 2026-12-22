#!/usr/bin/env bash
set -euo pipefail
names=(one "two three" $'four\n')
greet() {
  local who="${1:-world}"
  echo "hi ${who^} $(date +%Y) $((1 + 2 * ${#names[@]}))"
}
for n in "${names[@]}"; do greet "$n"; done | sort -u > /tmp/out 2>&1
if [[ -f /tmp/out && $1 =~ ^a.*b$ ]]; then
  cat <<END
some text with $HOME and `pwd`
END
elif (( 1 < 2 )); then :; else exit 1; fi
case "$1" in -h|--help) echo usage ;; *) shift ;; esac
