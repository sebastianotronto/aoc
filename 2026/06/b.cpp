#include "../lib.hpp"

constexpr Pos p1(47, 30);
constexpr Pos p2(29, 59);
constexpr Pos p3(56, 35);

int size_excluding(const map<int, set<int>>& g, const set<int>& r) {
	int s = g.size();
	for (const auto& [k, _] : g)
		if (r.contains(k))
			s--;
	return s;
}

int degree_excluding(const map<int, set<int>>& g, int v, const set<int>& r) {
	if (r.contains(v)) return 0;
	int s = g.at(v).size();
	for (auto w : g.at(v))
		if (r.contains(w))
			s--;
	return s;
}

int find_center(const map<int, set<int>>& g) {
	set<int> r, nr;
	while (size_excluding(g, r) > 1) {
		for (const auto& [k, _] : g)
			if (!r.contains(k) && degree_excluding(g, k, r) < 4)
				nr.insert(k);
		r.insert_range(nr);
		nr.clear();
	}

	for (const auto& [k, _] : g)
		if (!r.contains(k))
			return k;

	return -1;
}

vector<int> known(const set<int>& v, const map<int, Pos>& pos) {
	set<int> s;
	for (auto x : v)
		if (pos.at(x) != ErrPos)
			s.insert(x);
	return vector<int>(s.begin(), s.end());
}

Pos pos_from_2(Pos p, Pos q, const set<Pos>& assigned) {
	Pos a(p.x, q.y);
	Pos b(q.x, p.y);
	return assigned.contains(a) ? b : a;
}

Pos rem(Pos c, Pos p, Pos q, Pos r) {
	for (auto x : unit_steps) {
		Pos n = c + x;
		if (n != p && n != q && n != r)
			return n;
	}
	return ErrPos;
}

bool shared_neighbor(const map<int, set<int>>& g, int c, int v, int w) {
	for (auto x : g.at(v))
		for (auto y : g.at(w))
			if (x == y && x != c)
				return true;
	return false;
}

void fill5c(const map<int, set<int>>& g, int c, map<int, Pos>& pos) {
	// Fill the position of the center and its 4 neighbors.
	// To do this, we need to determine which of the center's neighbors
	// are adjacent, and which are opposite. We do this by looking at
	// their neighbors.
	// Then we arbitrarily put them into a cross shape.
	pos[c] = Pos(0, 0);
	set<int> v(g.at(c));

	int first = *v.begin(); // Arbitrary
	pos[first] = pos[c] + UP;
	v.erase(first);

	int second{0};
	for (auto x : v) {
		if (shared_neighbor(g, c, first, x)) {
			second = x;
			pos[second] = pos[c] + RIGHT; // Could be LEFT or RIGHT
			v.erase(second);
			break;
		}
	}

	for (auto x : v) {
		if (shared_neighbor(g, c, second, x)) {
			pos[x] = pos[c] + DOWN;
			v.erase(x);
			break;
		}
	}

	pos[*v.begin()] = pos[c] + LEFT;
}

map<int, Pos> get_pos(const map<int, set<int>>& g, int c) {
	set<Pos> assigned;
	map<int, Pos> pos;
	for (const auto& [k, _] : g)
		pos[k] = ErrPos;

	fill5c(g, c, pos);
	for (auto [k, p] : pos) assigned.insert(p);
	while (assigned.size() != g.size()) {
		// Expand from 3-neighbors
		for (const auto& [k, v] : g) {
			if (pos[k] == ErrPos || v.size() != 4)
				continue;
			auto w = known(v, pos);
			if (w.size() != 3)
				continue;

			int l = -1;
			for (auto x : v)
				if (find(w.begin(), w.end(), x) == w.end())
					l = x;
			pos[l] = rem(pos[k], pos[w[0]], pos[w[1]], pos[w[2]]);
			assigned.insert(pos[l]);
		}

		// Expand 2-neighbors
		for (const auto& [k, v] : g) {
			if (pos[k] != ErrPos)
				continue;
			auto w = known(v, pos);
			if (w.size() == 2) {
				pos[k] = pos_from_2(pos[w[0]], pos[w[1]], assigned);
				assigned.insert(pos[k]);
			}
		}
	}

	return pos;
}

Step transform(Step p, int sx, int sy, bool swap) {
	Step q(sx * p.dx, sy * p.dy);
	return swap ? Step(q.dy, q.dx) : q;
}

Pos triangulate(Pos q1, Pos q2, Pos q3, Pos q) {
	// Here q is the position of 2026 in the frame of reference where
	// pos[1] is q1, pos[2] is q2 and pos[3] is q3. We have to try the
	// 8 possible reorientations of the grid (2 choices of direction for
	// x, 2 for y and maybe swap x and y) to figure out the correct one.
	// Then we apply the transformation to q and we are done.
	Step v1 = p2 - p1;
	Step v2 = p3 - p1;
	Step w1 = q2 - q1;
	Step w2 = q3 - q1;
	for (auto sx : {-1, 1}) {
		for (auto sy : {-1, 1}) {
			for (auto s : {true, false}) {
				if (
					v1 == transform(w1, sx, sy, s) &&
					v2 == transform(w2, sx, sy, s)
				)
				return p1 + transform(q-q1, sx, sy, s);
			}
		}
	}
	return ErrPos;
}

int main() {
	map<int, set<int>> g;
	string line;
	while (getline(cin, line)) {
		size_t i{0};
		for (; line[i] != '-'; i++) ;
		int v = stoi(line.substr(0, i));
		auto w = parse_tokens<int>(line.substr(i+1), ",");
		g[v].insert_range(w);
		for (auto z : w)
			g[z].insert(v);
	}

	int c = find_center(g);
	auto pos = get_pos(g, c);

	cout << triangulate(pos[1], pos[2], pos[3], pos[2026]) << endl;
}
