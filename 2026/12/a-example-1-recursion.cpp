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
	cout << find_distance(rooms, sr) << endl;
}
