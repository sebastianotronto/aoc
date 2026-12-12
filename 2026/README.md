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
 12          -          -
 11   00:27:32          -
 10   00:35:38          -
  9   02:15:16          -
  8   00:13:05   00:34:20
  7   01:00:37   12:27:40
  6   00:32:08   03:24:49
  5   01:05:58   01:15:58
  4   00:20:31   00:22:08
  3   00:16:07   00:25:14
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

### Day 3: Foggy Forest

The first "map" problem of the year. Finally I can use [my
library](./2026/lib.hpp)! Except the default I chose of considering an
out-of-bounds position equivalent to `#` did not work this time; but
that's fine, my library isn't meant to cover all cases, just to speed
up the repetitive part and avoid debugging the same issues over and
over again.

My solution is quite simple: loop over all possible top-left corners
of the square, then loop over all possible side lengths, check the four
corners. For part 2, the side length has two component, the vertical
and horizontal lengths.

### Day 4: Perilous Pier

This was a fun one, although short, especially because my solution for
part 1 also solves part 2, after adjusting the input.

After fighting a bit with C++ strings and string views (why do I force
myself to do this?), I came up with this simple algorithm: for all lengths
n from 0 to the size of the string, check if the first n characters (the
*period*)repeated work. You do this by looping over the characters of
the string; if you encounter a `?`, you can skip; if you have a `?` in
the period and not in the main string, replace the `?` in the period
with the main string's character, and continue.

### Day 5: Rhythmic Factory

For this problem there is some work to do to parse and implement all the
operation. It's not hard, but it's easy to make silly mistakes (one of
mine: `return A / x` instead of `return x / A` for the division operation).

Then for part 1 you can use brute force: start with 0, apply all operations,
apply all operations to the results... if you make sure to remove duplicates,
your program will be pretty fast.

For part 2, brute force... also works? I thought I had to do something smarter,
but actually adjusting my code to discard numbers `> 9999` and stop when
no number was added was enough.

As for my implementation, I first tried to do the cool thing: make an
`Operation` class, with one subclass for each type of operation and a member
`operator()(int x) const { ... }` so that I could just apply an `Operation`
like a function... and I got lost in implementation details and I gave up.
So I replaced it with a stupid `switch` statement, and it worked like a
charm. Frankly I am wasting more time trying to write nice C++ code than
I do actually solving the problem.

### Day 6: Obscured Airfield

This was a hard one for me! Maybe I missed an easier solution, but mine
was conceptually fairly simple, but tricky to write down in code. At least
I have not made silly coding mistakes (although I did make conceptual ones)
and my final solution was correct on first try! Also, I have used a couple
of classes that I implemented in [my library](./2026/lib.hpp) to work with
2D vectors and points (`Pos` and `Step`); they made my code a bit cleaner,
but they did not speed things up.

In the problem we are given a description of a regular, square 2D grid
as a graph, and we have to "untangle" it. For part 1 we need to find the
center of the grid. I did this by looking at nodes that had less than 4
neighbors, and were thus at the corners or edge of the grid. Removing these
nodes gives a smaller grid, and we can repeat this step until only the
center is left.

Part 2 is harder, because we have to determine the entire layout of the
grid. We are given the position of 3 nodes as a frame of reference, and
we have to find the position of a fourth one. For my solution, first I
find the center using the code for part 1, and assign to it position (0, 0).
Then I give an arbitrary position that is a unit of distance from (0, 0)
to the neighbors of the center, making sure to assign adjacent positions
to nodes that are adjacent to each other (this can be done by checking if
they have neighbors in common other than the center). Then I proceed outwards,
assigning a position to all nodes that have two adjacent neighbors (the
"corners") and to all those that a neighbor whose 3 other neighbors already
have a position. Finally, I need to match my frame of reference (determined
by the positions I assigned to the 4 neighbors of the center) to the
provided one, using the 3 given points, and translate the position of
the requested node from my frame of reference to the correct one.

The code is quite long, especially for part 2. I left some comments,
hopefully this makes it easier to read.

EDIT: People online suggested solving part 2 starting from a *corner*, instead
of a center like I did. This idea leads indeed to a simpler solution, that I
have now implemented in [06/alternative_solution.cpp](06/alternative_solution.cpp).
The final step (triangulating the position of 2026) is the same.
Still a fairly complex solution, in my opinion.

### Day 7: Lava Flows

This was another hard one. To begin with, it took me around 50 minutes
just to *read the input* for part 1. After that, part 1 is quite simple:
you apply directly the piece information each line gives you to determine
new positions, and repeat until you find where `SHOVEL` is.

Part 2 is more complicated, because it can happen that no single piece of
information can be used alone to determine new positions, while you can
make progress by combining two or more. For example, if you know the following:

* The position of `A`
* That  `B` is between `A` and `C`
* The distance (as a vector) between `B` and `C`

Then you can determine the position of all 3 (because the distance between
`A` and `B` is the same as that between `B` and `C`).

So at first I tried to combine the information "manually". My first idea
was to merge all the set of 3 points that were all on the same line,
repeat as I found more position, and hope that it was enough. But this
method would still fail in the example above, because we also need to
combine pieces of information of different type.

At some point I realized the right approach to this problem was via linear
algebra: each line in the input can be phrased as a linear equation,
and all positions can be found by solving the linear system. So I
implemented a linear system solver in [my library](lib.hpp).

To be honest, the last two problems have been interesting to think about,
but horrible to write. I hope the next ones are less code-heavy, because
I am seriously considering stopping early this year.

### Day 8: Word Pass

This was a nice break from the previous two problems. First of all, the
input is small enough that it can be read by eye and hard-coded in your
program. I did not do it, but it is an option if you've had enough of
input-parsing from yesterday's problem.

Part 1 is a classic "just implement this algorithm we tell you". For
part 2, the algorithm stays the same, but it cannot be applied naïvely:
the in-construction password string would become too large to fit in
memory by the time you complete it. So we have to be smart and only
save the parts we need: the beginning and the end. More precisely, we
can save only the first 30 million characters or so (the construction
algorithm only uses the first 1 + 2 + 3 + 4 + ... characters) and
after that point we just need to keep track how long the string is.
This until we get close to the start of the start of the real password,
but at which point we need to find the next "block" again.

### Day 9: Peaceful Parlor

Very hard problem, it took me more than 2 hours to solve part 1. This was
in large part because of implementation errors.

So part 1 is *almost* like a puzzle game I have been playing recently.
I know it as Loopy River from [Inkwell Games](https://inkwellgames.com), but
it may be popular with other names too. It is very similar to [Loopy by
Simon Tatham](https://www.chiark.greenend.org.uk/~sgtatham/puzzles/js/loopy.html).

Anyway, I have some utility classes in my library, and I started using
them. But at some point I realized I had a wrong implementation (the
y axis was inverted, and maybe also x and y were swapped, I don't remember
exactly). When I fixed my library, part 1 was relatively easy to solve,
although my implementation is long and messy.

Part 2 is *exactly* like Loopy River: now we are also given the extra
condition that the circuit path must be all connected. So after applying
the basic rules that we used in part 1, I thought of implementing a simple
backtracking algorithm to guess each next move. We also have to check for
"early loops". In any case, my simple algorithm, as well as the 2 or 3
more complex version I made, were not fast enough. The recursion just
goes too deep (400+ nested guesses). So I am either missing some trick,
or I have to take advantage of some special properties of the input that
I have not noticed yet.

Either way, for the first time since I started taking these problems somewhat
seriously, I can't get both stars within 24 hours.

### Day 10: Icy Expanse

Thanks to my (now fixed) 2D maps library, solving part 1 was much relatively
easy: moving each robot to its shelter is a simple graph search. Here it is
important to note that in all inputs each robot lies in a region that is
isolated from each other robot, and contains only one shelter; so the the
condition that robots can never be in the same spot is trivially satisfied.

EDIT: Re-reading the problem statement, it is actually specified in the problem
statement that robots are isolated from each other, so the sentence *Two robots
may not simultaneously occupy the same path or shelter* is apparently not an
extra condition, but just... There to confuse us? Not sure.

For part 2, all robots move simultaneously, so the graph search becomes more
complex. Now the state of the puzzle is defined by the positions of *all*
robots, and the search is too long to keep track of all visited states. And
once again, I am blocked! I tried at least 5 different strategies, all of
them too slow. This sounds like a fun project to spend some time on, but I
do not have time to figure this out.

### Day 11: Sprawling Warehouse

Part 1 is simple, just apply the instruction. Parsing the input takes most
of the code.

For part 2, one can try to do each step in reverse. Each instruction can
lead to a given number x in up to two ways, so the inverse will return
one or two numbers. Unfortunately, this number quickly explodes and a
simple recursion to count the occurrencies will not suffice.

### Day 12: Unfathomable Workshop

For this problem, I first spent some writing a program that solves the
example case (no recursion expansion). Then for the actual problem, I
figured like in the past I was not supposed to actually solve it,
because the input has some very particular property that makes the
problem much easier (a property that the example case may not have).
This is often the case on the last day of the AoC.

After looking at the shortest path to cross each single rooms, I noticed
that many (most?) had one or more unreachable sides. So I guessed that,
whatever the level of recursion, every room would have only one opening
on each side. I wrote some [code](12/a-confirm-single-holes.cpp)
to confirm this is. Then I also guessed that each room's openings are
always at the center of the side, but I did not check it. By the way,
none of this is true in the example.

This simplifies the problem a lot: for each room and for each recursion
level, we just need to compute the shortest distance between pairs of
sides.

So I started writing the recursive thing, and... it doesn't work. I can't
debug my code against the small example, becuase it is not supposed to work
there - it not the same problem. So I am not really sure if my logic is wrong,
if my implementation is buggy, or if some of my assumptions about the problem
are wrong. There problems were even figuring out the *actual* problem statement
is a puzzle suck.

## Final comment

So this year I did very poorly. This is only the third year that I put some
effort in completing each daily puzzle on the day it comes out, and the
past two years I could always solve both parts within 24 hours. This time
I failed 4 of them. I am not sure if the problems were just too hard, or if
I am supposed to rely on some particular properties of the inputs - probably
a mix of both. I am really pissed about Day 10 (and in part about Day 9), I
know a lot of techniques for this kind of problems, and none of them worked.

I might go back and try to solve Day 11, because I have a pretty good
idea in mind. But apart from this, I am done waking up at 5:40 just to
spend 2 hours writing text-parsing code and then give up when the problem gets
interesting.
