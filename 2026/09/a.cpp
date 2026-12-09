#include "../lib.hpp"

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
	Dirs() : blocked{}, confirmed{} {}

	bool is_done() const { return blocked.size() >= 2; }
	bool confirms(Step s) const { return confirmed.contains(s); }
	bool blocks(Step s) const { return is_done() && blocked.contains(s); }

	void confirm(Step s) { confirmed.insert(s); fix(); }
	void block(Step s) { blocked.insert(s); fix(); }
	void block_all() { blocked = {UP, DOWN, LEFT, RIGHT}; }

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

private:
	set<Step> blocked;
	set<Step> confirmed;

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

void fill_dots(Map& m, DirMap& dm) {
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (dm[p].is_done() && m[p] == '.')
				m[p] = dm[p].to_char();

			// Confirm / block neighbors of p
			for (Step s : {UP, DOWN, LEFT, RIGHT}) {
				Pos q = p + s;
				if (!m.in_bounds(q)) continue;
				if (dm[p].blocks(s)) dm[q].block(-s);
				if (dm[p].confirms(s)) dm[q].confirm(-s);
			}
		}
	}
}

int main() {
	Map m(cin);
	DirMap dm(m);
	for (size_t i = 0; i < m.ncols || i < m.nrows; i++)
		fill_dots(m, dm);
	//cout << m;
	cout << value(m) << endl;
}
