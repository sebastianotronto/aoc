#include "../lib.hpp"

constexpr size_t inf = 999999999999;
constexpr size_t S = 4;

class Vpos {
public:
	Vpos(size_t n) : v(n) {}
	Vpos(const vector<Pos> x) : v(x) {}

	Pos& operator[](size_t i) { return v[i]; }
	const Pos& operator[](size_t i) const { return v[i]; }
	size_t size() const { return v.size(); }

	bool operator==(const Vpos& other) const {
		if (size() != other.size()) return false;
		for (size_t i = 0; i < v.size(); i++)
			if (v[i] != other.v[i])
				return false;
		return true;
	}

	bool operator<(const Vpos& other) const {
		if (size() < other.size()) return true;
		if (size() > other.size()) return false;
		for (size_t i = 0; i < v.size(); i++)
			if (v[i] != other.v[i])
				return v[i] < other.v[i];
		return false;
	}

	bool all_in_shelter(const Map& m) const {
		for (auto r : v)
			if (m.at(r) != 'S')
				return false;
		return true;
	}

	Vpos move_all(const Map& m, Step s) const {
		Vpos w(size());
		for (size_t i = 0; i < size(); i++)
			w[i] = m.can_move(v[i], s) ? v[i] + s : v[i];
		return w;
	}

	size_t bound(const map<Pos, size_t>& d) const {
		size_t b{0};
		for (auto r : v)
			b = max(b, d.at(r));
		return b;
	}

private:
	vector<Pos> v;
};

void fill_bounds_single(const Map& m, const Vpos& p, map<Pos, size_t>& dd) {
	queue<pair<size_t, Pos>> q;
	for (size_t i = 0; i < p.size(); i++) {
		dd[p[i]] = 0;
		q.push({0, p[i]});
	}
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

size_t dfs_all(
	const Map& m,
	Vpos p,
	const map<Pos, size_t>& d,
	size_t c,
	size_t M
) {
	if (p.all_in_shelter(m)) return c;
	size_t b = p.bound(d);
	if (c + b > M) return inf;

	// First we do a bounded BFS
	vector<pair<size_t, Vpos>> pp{{b, p}}, qq;
	for (size_t i = 0; i <= S; i++) {
		for (const auto& [ob, rr] : pp) {
			if (rr.all_in_shelter(m))
{
if (c+i==20)cout<<"ret1\n";
				return c+i;
}
			for (Step s : unit_steps) {
				auto ss = rr.move_all(m, s);
				if (ss.all_in_shelter(m))
{
if (c+i+1==20)cout<<"ret2\n";
					return c+i+1;
}
				auto bb = max(ob-1, ss.bound(d));
				if (c + i + bb > M)
					continue;
				qq.push_back({bb, ss});
			}
		}
		pp = qq;
		qq.clear();
	}

	// Then we do a DFS using the endpoints of the previous BFS
	size_t u = inf;
	using Elem = pair<size_t, Vpos>;
	priority_queue<Elem, vector<Elem>, greater<Elem>> pq(pp.begin(), pp.end());
	while (!pq.empty()) {
		auto [b, qq] = pq.top();
		if (b+c+S >= u)
{
if (u==20)cout<<"ret3\n";
			return u;
}
		pq.pop();
		u = min(u, dfs_all(m, qq, d, c+S, M));
	}
if (u==20)cout<<"ret4\n";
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
	fill_bounds_single(m, shelters, d);

	size_t sol = inf;
	for (size_t maxdepth = 0; sol == inf; maxdepth += S)
{
cout << "depth " << maxdepth << endl;
		sol = dfs_all(m, robots, d, 0, maxdepth);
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
return 0;
		} else {
			oss << line << "\n";
		}
	}
	auto is = istringstream(oss.str());
	sol *= solve(Map(is));

	cout << sol << endl;
}
