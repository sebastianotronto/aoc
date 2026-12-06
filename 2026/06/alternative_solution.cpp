#include "../lib.hpp" // For utility classes Pos, Step and Graph

// Returns one of the 4 corners of the grid.
int any_corner(const Graph<>& g) {
	for (const auto& [v, e] : g.edges)
		if (e.size() == 2)
			return v;
	unreachable();
}

// Assign a position to each node, consistently.
// Returns the map id -> position and the width of the grid.
pair<map<int, Pos>, int> assign_pos(const Graph<>& g) {
	map<int, Pos> pos;
	map<int, vector<Pos>> parents;

	// Arbitrarily pick a bottom-left corner c and assign pos to neighbors
	auto c = any_corner(g);
	pos[c] = {0, 0};
	auto e = g.edges_from(c);
	pos[e[0].to] = {0, 1};
	pos[e[1].to] = {1, 0};
	int m{1};

	vector<int> frontier{e[0].to, e[1].to};
	while (pos.size() != g.size()) {
		for (auto v : frontier)
			for (auto e : g.edges_from(v))
				if (!pos.contains(e.to))
					parents[e.to].push_back(pos[v]);

		for (const auto& [v, p] : parents) {
			if (p.size() == 1) {
				// Must be bottom or left edge of the grid
				pos[v] = p[0].x == 0 ? p[0] + UP : p[0] + RIGHT;
				m = max(m, pos[v].x);
			} else if (p.size() == 2) {
				// Inner nodes, or top or right edge
				pos[v] = {max(p[0].x, p[1].x), max(p[0].y, p[1].y)};
				m = max(m, pos[v].x);
			}
		}

		auto next_frontier = views::keys(parents);
		frontier = vector<int>(next_frontier.begin(), next_frontier.end());
		parents.clear();
	}

	return {pos, m};
}

Step transform(Step p, int sx, int sy, bool swap) {
	Step q(sx * p.dx, sy * p.dy);
	return swap ? Step(q.dy, q.dx) : q;
}

// Find the position of q in the frame of reference defined by p1, p2 and p2,
// starting from its position in the frame of reference of q1, q2 and q3.
// We have to try the 8 possible reorientations of the grid (2 choices of
// direction for x, 2 for y and maybe swap x and y) to figure out the correct
// one. Then we apply the transformation to q.
Pos triangulate(Pos q1, Pos q2, Pos q3, Pos q) {
	constexpr Pos p1(47, 30);
	constexpr Pos p2(29, 59);
	constexpr Pos p3(56, 35);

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

	unreachable();
}



int main() {
	Graph<> g;
	string line;
	while (getline(cin, line)) {
		size_t i = line.find('-');
		int v = stoi(line.substr(0, i));
		for (auto z : parse_tokens<int>(line.substr(i+1), ",")) {
			g.add_edge(v, z);
			g.add_edge(z, v);
		}
	}

	auto [pos, m] = assign_pos(g);
	for (auto [k, v] : pos)
		if (v.x == m/2 && v.y == m/2)
			cout << "Center is " << k << endl;

	auto p = triangulate(pos[1], pos[2], pos[3], pos[2026]);
	cout << "Position of 2026 is " << p << endl;
}
