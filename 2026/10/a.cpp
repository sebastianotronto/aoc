#include "../lib.hpp"

size_t ds(const Map& m, Pos p) {
	bool visited[m.nrows][m.ncols];
	for (size_t i = 0; i < m.nrows; i++)
		for (size_t j = 0; j < m.ncols; j++)
			visited[i][j] = false;

	queue<pair<size_t, Pos>> q;
	q.push({0, p});
	while (!q.empty()) {
		auto [d, v] = q.front();
		q.pop();
		if (m[v] == 'S')
			return d;
		for (auto w : m.neighbors(v)) {
			if (!visited[w.x][w.y]) {
				visited[w.x][w.y] = true;
				q.push({d + 1, w});
			}
		}
	}
	unreachable();
}

// We assume robots are each in a "sealed off" region, i.e. two robots
// can never meet. This is the case in all the example and inputs maps.
size_t solve(Map m) {
	size_t s{0};
	for (auto r : m.all_pos('@'))
		s += ds(m, r);
	return s;
}

int main() {
	ostringstream oss;
	string line;
	size_t sol{1};
	while (getline(cin, line)) {
		if (line == "") {
			auto is = istringstream(oss.str());
			sol *= solve(Map(is));
			oss = ostringstream();
		} else {
			oss << line << "\n";
		}
	}
	auto is = istringstream(oss.str());
	sol *= solve(Map(is));

	cout << sol << endl;
}
