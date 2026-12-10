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

class AnnotatedCell {
public:
	set<Step> blocked;
	set<Step> confirmed;

	AnnotatedCell(char c = '.') : blocked{}, confirmed{} {
		if (c == '.') return;
		if (c == '#') {
			blocked = {UP, DOWN, LEFT, RIGHT};
		} else {
			confirmed = goes(c);
			fix();
		}
	}

	bool is_done() const { return blocked.size() >= 2; }
	bool is_done_good() const { return is_done() && confirmed.size() > 0; }
	bool is_confirmed(Step s) const { return confirmed.contains(s); }
	bool is_blocked(Step s) const { return blocked.contains(s); }
	
	set<Step> possible_steps() const {
		set<Step> p;
		for (Step s : {UP, DOWN, LEFT, RIGHT})
			if (!blocked.contains(s) && !confirmed.contains(s))
				p.insert(s);
		return p;
	}

	void confirm(Step s) { confirmed.insert(s); fix(); }
	void block(Step s) { blocked.insert(s); fix(); }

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

	friend ostream& operator<<(ostream& os, AnnotatedCell d) {
		os << "[blocked: ";
		for (auto x : d.blocked) cout << x << " ";
		os << "]\n[confirmed: ";
		for (auto x : d.confirmed) cout << x << " ";
		return os << "]";
	}

private:
	void fix() {
		fill_from(blocked, confirmed);
		fill_from(confirmed, blocked);
	}

	static void fill_from(set<Step>& a, set<Step>& b) {
		if (a.size() == 2 && b.size() != 2)
			for (Step s : {UP, DOWN, LEFT, RIGHT})
				if (!a.contains(s))
					b.insert(s);
	}
};

class AnnotatedMap {
public:
	size_t nrows;
	size_t ncols;

	AnnotatedMap(const Map& m) : nrows{m.nrows}, ncols{m.ncols}, v{} {
		for (size_t i = 0; i < nrows; i++) {
			vector<AnnotatedCell> r(ncols);
			for (size_t j = 0; j < ncols; j++) {
				r[j] = AnnotatedCell(m[Pos(i, j)]);
				if (i == 0) r[j].block(UP);
				if (i == m.nrows-1) r[j].block(DOWN);
				if (j == 0) r[j].block(LEFT);
				if (j == m.ncols-1) r[j].block(RIGHT);
			}
			v.push_back(r);
		}
	}

	bool is_filled() const {
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				if (!v[i][j].is_done())
					return false;
		return true;
	}

	const AnnotatedCell& operator[](Pos p) const { return v[p.x][p.y]; }
	AnnotatedCell& operator[](Pos p) { return v[p.x][p.y]; }

	Map to_map() const {
		Map m(nrows, ncols);
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				m[Pos(i, j)] = v[i][j].to_char();
		return m;
	}

	bool in_bounds(Pos p) const {
		return p.x >= 0 && p.x < nrows && p.y >= 0 && p.y < ncols;
	}
private:
	vector<vector<AnnotatedCell>> v;
};

pair<bool, size_t> fill_like_part_1_from(Pos pp, AnnotatedMap& m) {
	size_t count{0};
	queue<Pos> to_check;
	to_check.push(pp);
	while (!to_check.empty()) {
		Pos p = to_check.front();
		to_check.pop();

		// Confirm / block neighbors of p
		for (Step s : {UP, DOWN, LEFT, RIGHT}) {
			Pos q = p + s;
			if (!m.in_bounds(q)) continue;
			if (m[p].is_blocked(s)) {
				if (m[q].is_confirmed(-s)) {
					return {false, 0};
				} else if (!m[q].is_blocked(-s)) {
					if (m[q].blocked.size() >= 2)
						return {false, 0};
					m[q].block(-s);
					to_check.push(q);
					count++;
				}
			}
			if (m[p].is_confirmed(s)) {
				if (m[q].is_blocked(-s)) {
					return {false, 0};
				} else if (!m[q].is_confirmed(-s)) {
					if (m[q].confirmed.size() >= 2)
						return {false, 0};
					m[q].confirm(-s);
					to_check.push(q);
					count++;
				}
			}
		}
	}
	return {true, count};
}

pair<MapState, size_t> fill_like_part_1(AnnotatedMap& m) {
	size_t count{0};
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			auto [good, c] = fill_like_part_1_from(Pos(i, j), m);
			count += c;
			if (!good)
				return {IMPOSSIBLE, 0};
		}
	}

	return {m.is_filled() ? SOLVED : INCOMPLETE, count};
}

bool early_loop_at(Pos p, const AnnotatedMap& m) {
	bool v[m.nrows][m.ncols];
	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			v[i][j] = false;

	Pos prev(-1, -1);
	while (!v[p.x][p.y]) {
		v[p.x][p.y] = true;
		if (!m[p].is_done())
			return false;
		Pos nextp;
		for (Step s : m[p].confirmed) {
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
			if (m[Pos(i, j)].is_done_good() && !v[i][j])
				return true;
	return false;
}

bool early_loops(const AnnotatedMap& m) {
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done_good())
				return early_loop_at(p, m);
		}
	}
	return false;
}

pair<MapState, size_t> cleanup(AnnotatedMap& m) {
	auto [s, c] = fill_like_part_1(m);
	if (s == IMPOSSIBLE)
		return {IMPOSSIBLE, 0};

	if (early_loops(m))
		return {IMPOSSIBLE, 0};

	return {s, c};
}

pair<Pos, Step> next_guess(const AnnotatedMap& m) {
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done()) continue;
			return {p, *(m[p].possible_steps().begin())};
		}
	}

	return {ErrPos, Step(0, 0)};

// Heuristic: find the single attempt that produces the most moves
	size_t best{0};
	Pos bestp{ErrPos};
	Step bests;

size_t cc{0};
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done()) continue;
			for (Step s : m[p].possible_steps()) {
cc++;
				AnnotatedMap m2 = m;
				m2[p].confirm(s);
				auto [state, count] = cleanup(m2);
				if (state != IMPOSSIBLE && count > best) {
					best = count;
					bestp = p;
					bests = s;
				}
			}
		}
	}

cout << cc << " guesses, best gives " << best << " moves\n";
	return {bestp, bests};
}

bool fill_dots(AnnotatedMap& m, size_t depth = 0) {
	auto [state, _] = cleanup(m);
	if (state != INCOMPLETE)
		return state == SOLVED;

	// Try to fill the rest, backtrack if impossible
	while (!m.is_filled()) {
		auto [p, s] = next_guess(m);
		if (p == ErrPos) // No guess possible
			return false;
cout << "[" << depth << "] Trying " << s << " at " << p << endl;
		AnnotatedMap m2 = m;
		m2[p].confirm(s);
		if(fill_dots(m2, depth+1)) {
			m = m2;
			return true;
		} else {
			m[p].block(s);
			if (cleanup(m).first == IMPOSSIBLE)
				return false;
		}
	}

/*
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done()) continue;
			for (Step s : m[p].possible_steps()) {
cout << "[" << depth << "] Trying " << s << " at " << p << endl;
				AnnotatedMap m2 = m;
				m2[p].confirm(s);
				if(fill_dots(m2, depth+1)) {
					m = m2;
					return true;
				} else {
					m[p].block(s);
					if (cleanup(m).first == IMPOSSIBLE)
						return false;
					if (m[p].is_done())
						break;
				}
			}
		}
	}
*/

	return cleanup(m).first == SOLVED;
}

int main() {
	Map m(cin);
	AnnotatedMap am(m);
/*
cleanup(am);
cout << am.to_map();
return 0;
*/
	auto solved = fill_dots(am);
	auto mm = am.to_map();
	cout << mm;
	if (solved)
		cout << value(mm) << endl;
	else
		cout << "IMPOSSIBLE\n";
}
