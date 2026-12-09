#include "../lib.hpp"

enum MapState { SOLVED, INCOMPLETE, IMPOSSIBLE };

size_t factor(Pos p) {
	return 1 + p.x + 1000*p.y;
}

size_t base(const Map& m, Pos p) {
	switch (m.at(p)) {
	case '|': return 2;
	case '-': return 3;
	case 'F': return 5;
	case '7': return 7;
	case 'L': return 11;
	case 'J': return 13;
	}
	return 0;
}

size_t value(Map& m) {
	size_t s{0};
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			s += base(m, p) * factor(p);
		}
	}
	return s;
}

set<Step> goes(char c) {
	set<Step> s;
	if (set<char>{'J', 'L', '|'}.contains(c)) s.insert(UP);
	if (set<char>{'F', 'L', '-'}.contains(c)) s.insert(RIGHT);
	if (set<char>{'7', 'J', '-'}.contains(c)) s.insert(LEFT);
	if (set<char>{'F', '7', '|'}.contains(c)) s.insert(DOWN);
	return s;
}

class Dirs {
public:
	set<Step> blocked;
	set<Step> confirmed;

	Dirs() : blocked{}, confirmed{} {}

	bool is_done() const { return blocked.size() >= 2; }
	bool confirms(Step s) const { return confirmed.contains(s); }
	bool blocks(Step s) const { return is_done() && blocked.contains(s); }

	Step next_try() const {
		for (Step s : {UP, DOWN, LEFT, RIGHT})
			if (!blocked.contains(s) && !confirmed.contains(s))
				return s;
		throw runtime_error("Complete, cannot try new");
	}

	size_t unknown() const {
		size_t count{0};
		for (Step s : {UP, DOWN, LEFT, RIGHT})
			if (!blocked.contains(s) && !confirmed.contains(s))
				count++;
		return count;
	}

	void block_all() { blocked = {UP, DOWN, LEFT, RIGHT}; }
	bool confirm(Step s) {
		if (blocked.contains(s))
			return false;
		confirmed.insert(s);
		fix();
		return true;
	}
	bool block(Step s) {
		if (confirmed.contains(s))
			return false;
		blocked.insert(s);
		fix();
		return true;
	}

	char to_char() const {
		if (!is_done()) return '.';
		if (confirmed.contains(UP) && confirmed.contains(DOWN)) return '|';
		if (confirmed.contains(LEFT) && confirmed.contains(RIGHT)) return '-';
		if (confirmed.contains(UP) && confirmed.contains(LEFT)) return 'J';
		if (confirmed.contains(UP) && confirmed.contains(RIGHT)) return 'L';
		if (confirmed.contains(LEFT) && confirmed.contains(DOWN)) return '7';
		if (confirmed.contains(RIGHT) && confirmed.contains(DOWN)) return 'F';
		return '#';
	}

	friend ostream& operator<<(ostream& os, Dirs d) {
		os << "[blocked: ";
		for (auto x : d.blocked) cout << x << " ";
		os << "]\n[confirmed: ";
		for (auto x : d.confirmed) cout << x << " ";
		return os << "]";
	}

private:
	void fix() {
		if (blocked.size() != 4) {
			fill_from(blocked, confirmed);
			fill_from(confirmed, blocked);
		}
	}

	static void fill_from(set<Step>& a, set<Step>& b) {
		if (a.size() == 2 && b.size() != 2)
			for (Step s : {UP, DOWN, LEFT, RIGHT})
				if (!a.contains(s))
					b.insert(s);
	}
};

class DirMap {
public:
	DirMap(const Map& m) : v{} {
		for (size_t i = 0; i < m.nrows; i++) {
			vector<Dirs> r(m.ncols);
			for (size_t j = 0; j < m.ncols; j++) {
				char c = m.at(Pos(i, j));
				switch (c) {
				case '#':
					r[j].block_all();
					break;
				case '.':
					break;
				default:
					for (Step s : goes(c))
						r[j].confirm(s);
				}
				if (i == 0) r[j].block(UP);
				if (i == m.nrows-1) r[j].block(DOWN);
				if (j == 0) r[j].block(LEFT);
				if (j == m.ncols-1) r[j].block(RIGHT);
			}
			v.push_back(r);
		}
	}

	Dirs& operator[](Pos p) { return v[p.x][p.y]; }
private:
	vector<vector<Dirs>> v;
};

MapState fill_like_part_1(Map& m, DirMap& dm) {
	bool any_new = true;
	while (any_new) {
		any_new = false;
		for (size_t i = 0; i < m.nrows; i++) {
			for (size_t j = 0; j < m.ncols; j++) {
				Pos p(i, j);
				if (dm[p].is_done() && m[p] == '.') {
					m[p] = dm[p].to_char();
					any_new = true;
				}

				// Confirm / block neighbors of p
				for (Step s : {UP, DOWN, LEFT, RIGHT}) {
					Pos q = p + s;
					if (!m.in_bounds(q)) continue;
					if (dm[p].blocks(s))
						if (!dm[q].block(-s))
							return IMPOSSIBLE;
					if (dm[p].confirms(s))
						if (!dm[q].confirm(-s))
							return IMPOSSIBLE;
				}
			}
		}
	}
	return INCOMPLETE;
}

bool early_loop_at(Pos p, const Map& m, DirMap& dm) {
	bool v[m.nrows][m.ncols];
	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			v[i][j] = false;

	Pos prev(-1, -1);
	while (!v[p.x][p.y]) {
		v[p.x][p.y] = true;
		if (!dm[p].is_done())
			return false;
		Pos nextp;
		for (Step s : dm[p].confirmed) {
			if (p+s != prev) {
				nextp = p+s;
				break;
			}
		}
		prev = p;
		p = nextp;
	}

	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			if (m.at(Pos(i, j)) != '#' && !v[i][j])
				return true;
	return false;
}

bool early_loops(const Map& m, DirMap& dm) {
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m.at(p) != '.' && m.at(p) != '#')
				return early_loop_at(p, m, dm);
		}
	}
	return false;
}

MapState cleanup(Map& m, DirMap& dm) {
	if (auto s = fill_like_part_1(m, dm); s == IMPOSSIBLE)
		return IMPOSSIBLE;
	if (early_loops(m, dm))
		return IMPOSSIBLE;

	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			if (!dm[Pos(i, j)].is_done())
				return INCOMPLETE;
	return SOLVED;
}

Pos next_not_done(const Map& m, DirMap& dm) {
	for (size_t on = 2; on <= 4; on++) {
		for (size_t i = 0; i < m.nrows; i++) {
			for (size_t j = 0; j < m.ncols; j++) {
				Pos p(i, j);
				if (!dm[p].is_done() && dm[p].unknown() == on)
					return p;
			}
		}
	}
	return ErrPos;
}

tuple<Map, MapState> fill_dots(Map m, DirMap& dm, size_t depth = 0) {
	if (auto state = cleanup(m, dm); state != INCOMPLETE)
		return {m, state};

	// Try to fill the rest, backtrack if impossible
	for (Pos p = next_not_done(m, dm); p != ErrPos; p = next_not_done(m, dm)) {
cout << "[" << depth << "] Trying at " << p << endl;
		DirMap dm2 = dm;
		Step s = dm2[p].next_try();
		dm2[p].confirm(s);
		auto [mm, state] = fill_dots(m, dm2, depth+1);
		switch (state) {
		case SOLVED:
			return {mm, state};
		case IMPOSSIBLE:
			dm[p].block(s);
			cleanup(m, dm);
			break;
		case INCOMPLETE:
			break;
		}
	}

	MapState state = cleanup(m, dm);
	return {m, state};
}

int main() {
	Map m(cin);
	DirMap dm(m);
	auto [mm, state] = fill_dots(m, dm);
	cout << mm;
	switch (state) {
	case SOLVED:
		cout << value(mm) << endl;
		break;
	case INCOMPLETE:
		cout << "INCOMPLETE\n";
		break;
	case IMPOSSIBLE:
		cout << "IMPOSSIBLE\n";
		break;
	}
}
