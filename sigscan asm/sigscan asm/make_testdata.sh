#!/bin/sh
set -eu

VARIANT="${1:-1}"

case "$VARIANT" in
  1) SIG='\312\376\272\276\000\001' ;;
  2) SIG='MZ\220\000\336\300\336' ;;
  3) SIG='\023\067\300\336\023\067' ;;
  4) SIG='\272\255\360\015V1R' ;;
  5) SIG='\013\255\300\377\356' ;;
  6) SIG='\376\355\372\316GRP4' ;;
  7) SIG='U\211\345\353\376\220\220' ;;
  8) SIG='\253\253\253\254' ;;
  *) echo "Variant must be 1..8" >&2; exit 1 ;;
esac

rm -rf testdata
mkdir -p testdata
printf 'No signature here\n' > testdata/clean.txt
: > testdata/empty.bin
printf "$SIG" > testdata/exact.bin
printf 'prefix' > testdata/infected.bin
printf "$SIG" >> testdata/infected.bin
printf 'suffix' >> testdata/infected.bin
printf "$SIG" > testdata/second.bin
printf 'partial' > testdata/partial.bin
printf "$SIG" | head -c 2 >> testdata/partial.bin
printf 'Test data created for variant %s\n' "$VARIANT"
