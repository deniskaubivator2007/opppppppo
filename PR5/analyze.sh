#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p results
export LC_ALL=C
{ g++ --version; cppcheck --version; doxygen --version; gprof --version; } > results/versions.txt
tmp=$(mktemp -d)
trap 'rm -f "$tmp"/{income,checks,prof,large,gmon.out}; rmdir "$tmp"' EXIT
awk 'length($0)>1 {a[++n]=$0} END {for(i=0;i<1000000;i++) print a[i%n+1]}' PR3/tests.txt > "$tmp/large"
for v in PR3 PR5; do
  r="$PWD/results/$v"
  mkdir -p "$r"
  cppcheck --std=c++17 --enable=warning,style,performance,portability \
    --suppress=missingIncludeSystem "$v/src" "$v/tests.cc" >"$r/static.log" 2>&1
  g++ -std=c++17 -Wall -Wextra -pedantic -g -O1 -no-pie \
    -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer \
    "$v/tests.cc" -o "$tmp/checks"
  ASAN_OPTIONS=detect_leaks=1 "$tmp/checks" 2>&1 | tee "$r/sanitizers.log"
  g++ -std=c++17 -O2 "$v/src/main.cc" -o "$tmp/income"
  "$tmp/income" < "$v/tests.txt" > "$r/example.txt"
  g++ -std=c++17 -O1 -pg -g -no-pie "$v/src/main.cc" -o "$tmp/prof"
  (cd "$tmp"; ./prof < large > /dev/null; gprof ./prof gmon.out > "$r/profile.txt")
  printf 'PROJECT_NAME = %s\nINPUT = %s/src\nOUTPUT_DIRECTORY = "%s"\nEXTRACT_ALL = YES\nGENERATE_LATEX = NO\nHAVE_DOT = NO\nQUIET = YES\n' "$v" "$v" "$r" | doxygen - > "$r/docs.log" 2>&1
  test -s "$r/html/index.html"
done
diff -u results/PR3/example.txt results/PR5/example.txt > results/difference.txt
echo "Outputs match" | tee results/comparison.txt
for v in PR3 PR5; do
  echo "## $v"
  cat "results/$v/sanitizers.log"
  head -25 "results/$v/static.log"
  head -15 "results/$v/profile.txt"
done | tee results/summary.txt
