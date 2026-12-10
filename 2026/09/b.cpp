#include "../lib.hpp"

enum MapState { SOLVED, INCOMPLETE, IMPOSSIBLE };

class Annotation {
public:
	Annotation(uint8_t x = 0b111111) : a{x} {}

	void confirm(Step s) { a &= smask(s); }
	void block(Step s) { a &= ~smask(s); }
	bool is_confirmed(Step s) const { return a == (a & smask(s)); }
	bool is_blocked(Step s) const { return is_wall() || a == (a & ~smask(s)); }
	bool is_impossible() const { return a == 0; }
	bool is_done() const { return popcount(a) == 1; }
	bool is_wall() const { return a == 0b1000000; }

	vector<char> possible_chars() const {
		vector<char> p;
		if (a & left & down) p.push_back('7');
		if (a & left & up) p.push_back('J');
		if (a & left & right) p.push_back('-');
		if (a & right & up) p.push_back('L');
		if (a & right & down) p.push_back('F');
		if (a & up & down) p.push_back('|');
		return p;
	}

	vector<Step> confirmed_steps() const {
		vector<Step> v;
		for (Step s : {UP, DOWN, LEFT, RIGHT})
			if (is_confirmed(s))
				v.push_back(s);
		return v;
	}

	void set_to(char c) {
		switch (c) {
		case '-': a = 0b000001; break;
		case '7': a = 0b000010; break;
		case 'F': a = 0b000100; break;
		case '|': a = 0b001000; break;
		case 'J': a = 0b010000; break;
		case 'L': a = 0b100000; break;
		case '.': a = 0b111111; break;
		case '#': a = 0b1000000; break;
		default: throw runtime_error("Invalid char");
		}
	}

	char to_char() const {
		switch (a) {
		case 0b000001: return '-';
		case 0b000010: return '7';
		case 0b000100: return 'F';
		case 0b001000: return '|';
		case 0b010000: return 'J';
		case 0b100000: return 'L';
		case 0b1000000: return '#';
		default: return '.';
		}
	}
private:
	uint8_t a;

	static constexpr uint8_t up = 0b111000;
	static constexpr uint8_t down = 0b001110;
	static constexpr uint8_t left = 0b010011;
	static constexpr uint8_t right = 0b100101;

	static uint8_t smask(Step s) {
		if (s == UP) return up;
		if (s == DOWN) return down;
		if (s == LEFT) return left;
		if (s == RIGHT) return right;
		return 0;
	}
};

class AnnotatedMap {
public:
	size_t nrows;
	size_t ncols;

	AnnotatedMap(const Map& m) : nrows{m.nrows}, ncols{m.ncols}, v{} {
		for (size_t i = 0; i < nrows; i++) {
			vector<Annotation> r(ncols);
			for (size_t j = 0; j < ncols; j++) {
				r[j].set_to(m[Pos(i, j)]);
				if (i == 0) r[j].block(UP);
				if (i == m.nrows-1) r[j].block(DOWN);
				if (j == 0) r[j].block(LEFT);
				if (j == m.ncols-1) r[j].block(RIGHT);
			}
			v.push_back(r);
		}
	}

	Pos any_non_filled() const {
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				if (!v[i][j].is_done())
					return Pos(i, j);
		return ErrPos;
	}

	bool is_filled() const { return any_non_filled() == ErrPos; }

	const Annotation& operator[](Pos p) const { return v[p.x][p.y]; }
	Annotation& operator[](Pos p) { return v[p.x][p.y]; }

	bool in_bounds(Pos p) const {
		return p.x >= 0 && p.x < nrows && p.y >= 0 && p.y < ncols;
	}

	size_t value() const {
		size_t s{0};
		map<char, size_t> base = {
			{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}
		};
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				s += base[v[i][j].to_char()] * (1 + i + 1000*j);
		return s;
	}

	friend ostream& operator<<(ostream& os, const AnnotatedMap& m) {
		for (size_t i = 0; i < m.nrows; i++) {
			for (size_t j = 0; j < m.ncols; j++)
				os << m.v[i][j].to_char();
			os << "\n";
		}
		return os;
	}

private:
	vector<vector<Annotation>> v;
};

bool fill_like_part_1_from(Pos pp, AnnotatedMap& m) {
	if (m[pp].is_impossible())
		return false;

	queue<Pos> to_check;
	to_check.push(pp);
	while (!to_check.empty()) {
		Pos p = to_check.front();
		to_check.pop();

		for (Step s : {UP, DOWN, LEFT, RIGHT}) {
			Pos q = p + s;
			if (!m.in_bounds(q))
				continue;
			if (m[p].is_blocked(s) && !m[q].is_blocked(-s)) {
				m[q].block(-s);
				to_check.push(q);
			}
			if (m[p].is_confirmed(s) && !m[q].is_confirmed(-s)) {
				m[q].confirm(-s);
				to_check.push(q);
			}
			if (m[q].is_impossible())
				return false;
		}
	}
	return true;
}

MapState fill_like_part_1(AnnotatedMap& m) {
	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			if (!fill_like_part_1_from(Pos(i, j), m))
				return IMPOSSIBLE;

	return m.is_filled() ? SOLVED : INCOMPLETE;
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
		for (Step s : m[p].confirmed_steps()) {
			if (p+s != prev) {
				nextp = p+s;
				break;
			}
		}
		prev = p;
		p = nextp;
	}

	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done() && !m[p].is_wall() && !v[i][j])
				return true;
		}
	}
	return false;
}

bool early_loops(const AnnotatedMap& m) {
	for (size_t i = 0; i < m.nrows; i++) {
		for (size_t j = 0; j < m.ncols; j++) {
			Pos p(i, j);
			if (m[p].is_done())
				return early_loop_at(p, m);
		}
	}
	return false;
}

MapState cleanup(AnnotatedMap& m) {
	auto s = fill_like_part_1(m);

	if (s == IMPOSSIBLE || early_loops(m))
		return IMPOSSIBLE;

	return s;
}

bool fill_dots(AnnotatedMap& m, size_t depth = 0) {
	auto state = cleanup(m);
	if (state != INCOMPLETE)
		return state == SOLVED;

	// Try to fill the rest, backtrack if impossible
	Pos p = m.any_non_filled();
	auto possible = m[p].possible_chars();
	for (char c : possible) {
cout << "[" << depth << "] Trying " << c << " at " << p;
cout << " out of ";
for (auto x : possible) cout << x;
cout << endl;
		AnnotatedMap m2 = m;
		m2[p].set_to(c);
		if(fill_dots(m2, depth+1)) {
			m = m2;
			return true;
		}
//cout << "[" << depth << "] Done with " << c << " at " << p << endl;
	}
//cout << "[" << depth << "] out of loop\n";

	return false;
}

int main() {
	Map m(cin);
	AnnotatedMap am(m);
/*
cleanup(am);
cout << am;
return 0;
*/
	auto solved = fill_dots(am);
	cout << am;
	if (solved)
		cout << am.value() << endl;
	else
		cout << "IMPOSSIBLE\n";
}
