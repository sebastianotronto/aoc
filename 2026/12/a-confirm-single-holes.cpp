#include "../lib.hpp"

constexpr size_t inf = 999999999999;

static Pos getpos(const Map& m, Step s) {
	if (s == LEFT) return { (int)m.nrows / 2, 0 };
	if (s == RIGHT) return { (int)m.nrows / 2, (int)m.ncols - 1 };
	if (s == UP) return { 0, (int)m.ncols / 2 };
	if (s == DOWN) return { (int)m.nrows - 1, (int)m.ncols / 2 };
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
	ShortestRoutes(const Map& m) {
		vector<pair<Step, Step>> r = {
			{LEFT, RIGHT},
			{LEFT, UP},
			{LEFT, DOWN},
			{UP, DOWN},
			{UP, RIGHT},
			{DOWN, RIGHT}
		};
		for (auto [f, t] : r)
			mm[{f, t}] = search(m, getpos(m, f), getpos(m, t));
	}

	size_t route(Step from, Step to) const {
		if (mm.contains({from, to})) return mm.at({from, to});
		if (mm.contains({to, from})) return mm.at({to, from});
		return inf;
	}

	size_t route(pair<Step, Step> p) const {
		return route(p.first, p.second);
	}

	bool is_wall(Step s) const {
		for (auto t : unit_steps)
			if (route(s, t) != inf)
				return false;
		return true;
	}

	friend ostream& operator<<(ostream& os, const ShortestRoutes& sr) {
		for (auto const& [k, v] : sr.mm)
			if (v != inf)
				os << k.first << " -> " << k.second << ": " << v << endl;
		return os;
	}
private:
	map<pair<Step, Step>, size_t> mm;

	static size_t search(const Map& m, Pos from, Pos to) {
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
};

size_t find_distance(const map<char, Room>& rooms, const map<char, ShortestRoutes>& sr) {
	auto T = rooms.at('T');
	using Elem = tuple<size_t, Pos, Step>;
	priority_queue<Elem, vector<Elem>, greater<Elem>> pq;
	set<pair<Pos, Step>> v;
	for (size_t i = 0; i < T.nrows; i++)
		pq.push({0, Pos(i, 0), LEFT});

	while (!pq.empty()) {
		auto [d, p, s] = pq.top();
		pq.pop();
		if (p.y == T.ncols-1 && s == RIGHT)
			return d;
		if (v.contains({p, s}))
			continue;
		v.insert({p, s});

		// Step into next room
		if (s == LEFT && p.y != 0)
			pq.push({d+1, p+LEFT, RIGHT});
		if (s == RIGHT && p.y != T.ncols-1)
			pq.push({d+1, p+RIGHT, LEFT});
		if (s == UP && p.x != 0)
			pq.push({d+1, p+UP, DOWN});
		if (s == DOWN && p.x != T.nrows-1)
			pq.push({d+1, p+DOWN, UP});

		// Walk room
		char name = T.recursive.at(p);
		for (auto ss : unit_steps) {
			if (ss == s) continue;
			auto q = p + ss;
			size_t dd = sr.at(name).route(s, ss);
			if (dd != inf)
				pq.push({d+dd, p, ss});
		}
	}
	return inf;
}

set<char> walls(const map<char, ShortestRoutes>& sr, Step s) {
	set<char> x;
	for (auto const& [k, v] : sr)
		if (v.is_wall(s))
			x.insert(k);
	return x;
}

int main() {
	map<char, Room> rooms;
	map<char, ShortestRoutes> sr;
	string line;
	while (getline(cin, line)) {
		if (line == "") getline(cin, line);
		char name = line[6];
		rooms[name] = Room(cin);
		sr[name] = ShortestRoutes(rooms[name].mundane);
	}

	auto walls_left = walls(sr, LEFT);
	auto walls_right = walls(sr, RIGHT);
	auto walls_up = walls(sr, UP);
	auto walls_down = walls(sr, DOWN);

	for (auto const& [name, room] : rooms) {
		size_t hl{0}, hr{0}, hu{0}, hd{0}, n{room.nrows}, m{room.ncols};
		for (size_t i = 0; i < n; i++) {
			if (!walls_left.contains(room.recursive[Pos(i, 0)])) hl++;
			if (!walls_right.contains(room.recursive[Pos(i, m-1)])) hr++;
		}
		for (size_t j = 0; j < m; j++) {
			if (!walls_up.contains(room.recursive[Pos(0, j)])) hu++;
			if (!walls_down.contains(room.recursive[Pos(n-1, j)])) hd++;
		}
		if (hl > 1) cout << "Room " << name << " has " << hl << " left holes\n";
		if (hr > 1) cout << "Room " << name << " has " << hr << " right holes\n";
		if (hu > 1) cout << "Room " << name << " has " << hu << " up holes\n";
		if (hd > 1) cout << "Room " << name << " has " << hd << " down holes\n";
	}

	//cout << find_distance(rooms, sr) << endl;
}
