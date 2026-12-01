#!/bin/sh

echo "base.cpp:"
printf "%d\n" 40000 | ./base
printf "%d\n" 50000 | ./base

echo "mid.cpp:"
printf "%s\n%c\n%c\n" "hello world" "l" "5" | ./mid
printf "%s\n%c\n%c\n" "The lazy fox jumps over the lazy dog" "o" "N" | ./mid

echo "high.cpp:"
printf "%d\n%d\n%d\n%d\n%d\n%d\n" 4 -1000 50 2000 40000 50 | ./high
printf "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n" 6 -1000 50 2000 3567 40404 99999 51 | ./high
