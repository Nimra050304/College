#!/usr/bin/env bash

x="Nimra"
y=1
echo "Hello $x"
read -r -p "Enter your department: " dept
echo "Ok, you are from department of $dept"
read -r -p "Enter your city: " z
echo "So, you are from: $z"
echo "Your shell script name is $0"
echo "First argument: ${1:-}"
echo "Second argument: ${2:-}"
echo "Number of arguments: $#"
printf 'Argument: %s\n' "$@"
echo
echo "Your biodata summarised:"
echo "Your Name: $x"
echo "Your Roll Number: $y"
echo "Your Department: $dept"
echo "Your City: $z"
echo "Your entered arguments: $*"
