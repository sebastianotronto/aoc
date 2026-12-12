#include "../lib.hpp"

// Note: all rooms have only one entrance per side, even in "recursive" mode.
// This was confimed using a-confirm-single-holes.cpp.

constexpr size_t inf = 999999999999;

static Pos getpos(int nrows, int ncols, Step s) {
	if (s == LEFT) return { nrows / 2, 0 };
	if (s == RIGHT) return { nrows / 2, ncols - 1 };
	if (s == UP) return { 0, ncols / 2 };
	if (s == DOWN) return { ncols / 2 };
	throw runtime_error("Step is not LRUD");
}

class Room {
public:
	Map recursive;
	Map mundane;
	size_t nrows;
	size_t ncols;

	Room() : mundane(), recursive() {}
	Room(istream& in) {
		string line;
		getline(cin, line);
		recursive = Map(in, '#', "");
		mundane = Map(in, '#', "");
		nrows = mundane.nrows;
		ncols = mundane.ncols;
	}
};

class ShortestRoutes {
public:
	ShortestRoutes() {}

	bool contains(Step from, Step to) const {
		return mm.contains({from, to});
	}

	size_t route(Step from, Step to) const {
		return mm.at({from, to});
	}

	const size_t add(Step from, Step to, size_t d) {
		mm[{from, to}] = d;
		mm[{to, from}] = d;
		return d;
	}
private:
	map<pair<Step, Step>, size_t> mm;
};

size_t mundane_search(const Map& m, Step sfrom, Step sto) {
	if (sfrom == sto) return 0;
	Pos from = getpos(m.nrows, m.ncols, sfrom);
	Pos to = getpos(m.nrows, m.ncols, sto);
	map<Pos, size_t> d;
	queue<Pos> q;
	d[from] = 0;
	q.push(from);
	while (!q.empty()) {
		Pos p = q.front();
		q.pop();
		for (auto v : m.neighbors(p)) {
			if (v == to)
				return d[p] + 1;
			if (!d.contains(v)) {
				d[v] = d[p] + 1;
				q.push(v);
			}
		}
	}
	return inf;
}

size_t f(
	char room,
	Step from,
	Step to,
	map<char, Room>& rooms,
	vector<map<char, ShortestRoutes>>& mem,
	size_t r
) {
	if (mem[r].contains(room) && mem[r][room].contains(from, to))
		return mem[r][room].route(from, to);

	if (from == to)
		return mem[r][room].add(from, to, 0);

	if (r == 0) {
		size_t d = mundane_search(rooms[room].mundane, from, to);
		return mem[r][room].add(from, to, d);
	}

	size_t nrows = rooms[room].nrows;
	size_t ncols = rooms[room].ncols;
	using Elem = tuple<size_t, Pos, Step>;
	priority_queue<Elem, vector<Elem>, greater<Elem>> pq;
	set<pair<Pos, Step>> v;
	pq.push({0, getpos(nrows, ncols, from), from});

	while (!pq.empty()) {
		auto [d, p, s] = pq.top();
		pq.pop();
		if (p == getpos(nrows, ncols, s) && s == to)
			return mem[r][room].add(from, to, d);
		if (v.contains({p, s}))
			continue;
		v.insert({p, s});

		// Step into next room
		if (s == LEFT && p.y != 0)
			pq.push({d+1, p+LEFT, RIGHT});
		if (s == RIGHT && p.y != ncols-1)
			pq.push({d+1, p+RIGHT, LEFT});
		if (s == UP && p.x != 0)
			pq.push({d+1, p+UP, DOWN});
		if (s == DOWN && p.x != nrows-1)
			pq.push({d+1, p+DOWN, UP});

		// Walk room
		char next = rooms[room].recursive.at(p);
		for (auto t : unit_steps) {
			auto q = p + t;
			auto dd = f(next, s, t, rooms, mem, r-1);
			if (dd != inf && dd != 0)
				pq.push({d+dd, p, t});
		}
	}
	return mem[r][room].add(from, to, inf);
}

int main() {
	map<char, Room> rooms;
	string line;
	while (getline(cin, line)) {
		if (line == "") getline(cin, line);
		char name = line[6];
		rooms[name] = Room(cin);
	}

	vector<map<char, ShortestRoutes>> mem(10);
	cout << f('T', LEFT, RIGHT, rooms, mem, 2) << endl;
}
