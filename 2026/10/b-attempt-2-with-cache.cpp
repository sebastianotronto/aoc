#include "../lib.hpp"

constexpr size_t inf = 999999999999;
constexpr size_t R = 2;

class Cache {
public:
	Cache(vector<Pos> p) : front{0} {
		for (size_t i = 0; i < R; i++)
			a[i] = p;
	}

	void push(vector<Pos> p) {
		a[front] = p;
		front = (front + 1) % R;
	}

	bool contains(const vector<Pos>& p) const {
		for (const auto& v : a)
			if (v == p)
				return true;
		return false;
	}

private:
	array<vector<Pos>, R> a;
	size_t front;
};

void fill_bounds_single(const Map& m, Pos p, map<Pos, size_t>& dd) {
	queue<pair<size_t, Pos>> q;
	dd[p] = 0;
	q.push({0, p});
	while (!q.empty()) {
		auto [d, v] = q.front();
		q.pop();
		for (auto w : m.neighbors(v)) {
			if (!dd.contains(w)) {
				dd[w] = d+1;
				q.push({d+1, w});
			}
		}
	}
}

size_t bound(const vector<Pos>& p, const map<Pos, size_t>& d) {
	size_t b{0};
	for (auto r : p)
		b = max(b, d.at(r));
	return b;
}

bool all_in_shelter(const Map& m, const vector<Pos>& v) {
	for (auto r : v)
		if (m.at(r) != 'S')
			return false;
	return true;
}

bool any_moves(const Map& m, const vector<Pos>& v, Step s) {
	for (auto r : v)
		if (m.can_move(r, s))
			return true;
	return false;
}

vector<Pos> move_all(const Map& m, const vector<Pos>& v, Step s) {
	vector<Pos> w;
	for (auto r : v)
		w.push_back(m.can_move(r, s) ? r + s : r);
	return w;
}

size_t dfs_all(
	const Map& m,
	vector<Pos> p,
	const map<Pos, size_t>& d,
	size_t c,
	size_t M,
	Cache& cache
) {
	if (all_in_shelter(m, p)) return c;
	if (c + bound(p, d) > M) return inf;

	size_t u = inf;
	for (Step s : unit_steps) {
		auto newp = move_all(m, p, s);
		if (!cache.contains(newp)) {
			auto newc = cache;
			newc.push(newp);
			u = min(u, dfs_all(m, newp, d, c+1, M, newc));
		}
	}
	return u;
}

// We assume robots are each in a "sealed off" region, i.e. two robots
// can never meet. This is the case in all the example and inputs maps.
// We use an iterative-deepening DFS, using the distances for individual
// robots as a lower bound (IDA*).
// We also keep track of the last R states reached to avoid short loops.
size_t solve(Map m) {
	auto robots = m.all_pos('@');
	auto shelters = m.all_pos('S');
	map<Pos, size_t> d;
	for (auto s : shelters)
		fill_bounds_single(m, s, d);

	size_t sol = inf;
	for (size_t maxdepth = 0; sol == inf; maxdepth++)
{
cout << "depth " << maxdepth << endl;
		Cache cache(robots);
		sol = dfs_all(m, robots, d, 0, maxdepth, cache);
}
cout << "found " << sol << endl;
	return sol;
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
