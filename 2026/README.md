# Advent of Code 2026

Run with `./run.sh DD P`, where `DD` is the day (e.g. `07`) and `P` is the
part (`a` or `b`). Input is read from stdin.

Example

```
./run.sh 01 a <input_file
```

## Personal times

```
Day   -Part 1-   -Part 2-
  2   00:14:55   00:30:10
  1   00:16:56   00:19:07
```

## Daily comments (spoilers!)

### Day 1: Dusty Shed

This day was for fixing the issues in my setup and remembering how
`std::getline` works. Also, my first submitted answer had a typo,
so I wasted like 10 extra minutes there.

As for the solution: the numbers are all less than `1000`, save them
in an array of pairs `(frequency, number)`, sort on frequency, multiply
last 3 (part 1) or the first 3 with non-zero frequency (part 2).

### Day 2: Fulminating Farmland

Similar to Day 1, the problem was easy, but I wasted some time because
of errors in my setup, and a littl quirk of C++. Quiz: will these two
functions return the same value?

```
int f1() {
	int r = 0;
	for (auto c : "xyz") r++;
	return r;
}

int f2() {
	int r = 0;
	std::string xyz = "xyz";
	for (auto c : xyz) r++;
	return r;
}
```

Hint: `"xyz"` is not an `std::string`.

Anyway, for the solution: for part 1 you just need to write the appropriate
"distance function" between one color and the next; for part 2, I first
counted how many of each color the program had, and then looped over them
in the fixed order that guarantees the longest total distance (`rvbgyo`).
