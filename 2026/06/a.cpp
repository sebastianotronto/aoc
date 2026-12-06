#include "../lib.hpp"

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

	set<int> r, nr;
	while (size_excluding(g, r) > 1) {
		for (const auto& [k, _] : g)
			if (!r.contains(k) && degree_excluding(g, k, r) < 4)
				nr.insert(k);
		r.insert_range(nr);
		nr.clear();
	}

	if (size_excluding(g, r) == 0) {
		cout << "Error: removed all" << endl;
	} else {
		for (const auto& [k, _] : g)
			if (!r.contains(k))
				cout << k << endl;
	}
}
