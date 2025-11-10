#!/bin/bash
# run_tests.sh - chạy dp và brute trên các instance trong ../data
# usage: ./run_tests.sh

BIN=./knapsack
DATADIR=../data
OUT=results.csv

if [ ! -f $BIN ]; then
  echo "Binary $BIN not found. Build first (g++ -std=c++17 -O2 ...)."
  exit 1
fi

echo "Mode,Instance,Profit,Cost,Runtime_ms,SelectedIDs" > $OUT

for inst in instance_small.txt instance_medium.txt instance_large.txt; do
  echo "Running DP on $inst..."
  $BIN $DATADIR/$inst dp | sed "1d" | while IFS= read -r line; do
    # first CSV header line will be printed by program; we remove it
    echo "dp,$inst,$line" >> $OUT
  done

  echo "Running BRUTE on $inst..."
  $BIN $DATADIR/$inst brute | sed "1d" | while IFS= read -r line; do
    echo "brute,$inst,$line" >> $OUT
  done
done

echo "Results appended to $OUT"
