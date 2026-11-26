#!/bin/sh

usage() {
	echo "Usage: $0 DD P [-d]"
	echo "Re-build (if needed) and run day DD part P."
	echo "DD must have leading zero if one digit. Part must be either a or b."
	echo "If -d is specified, build with -g and sanitizers."
	echo "Input is always from stdin, output to stdout."
}

age() {
	stat -c '%Y' "$1" 2&>/dev/null || echo 0
}

if [ -z "$2" ]; then
	usage
	exit 1
fi

day="$1"
part="$2"
src="$day/$part.cpp"
out="$day/a$3.out"

build() {
	if [ "$3" = "-d" ]; then
		g++ -std=c++23 -g3 -fsanitize=address,undefined "$src" -o "$out"
	else
		g++ -std=c++23 -O2 "$src" -o "$out"
	fi
}

if [ "$(age "$out")" -le "$(age "$src")" ]; then
	build && "$out"
else
	"$out"
fi
