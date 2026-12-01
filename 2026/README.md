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
  1   00:16:56   00:19:07
```

## Daily comments (spoilers!)

### Day 1: Dusty Shed

This day was for fixing the issues in my setup and remembering how
`std::getline` works. Also, my first submitted answer had a typo,
so I wasted like 10 extra minutes there.

As for the solution: the numbers are all less than `1000`, save them
in an array of pairs `(frequency, number)`, sort on frequency, multiply
last 3 (part a) or the first 3 with non-zero frequency (part b).
