#include "../lib.hpp"

constexpr size_t inf = 999999999999;
constexpr size_t S = 4;
constexpr size_t MEMSIZE = 1000000;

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

	bool can_move(const Map& m, Step s) const {
		return move_all(m, s) != *this;
	}

	size_t bound(const map<Pos, size_t>& b) const {
		size_t r{0};
		for (auto x : v)
			r = max(r, b.at(x));
		return r;
	}

	friend ostream& operator<<(ostream& os, const Vpos& vpos) {
		os << "[ ";
		for (size_t i = 0; i < vpos.size(); i++)
			os << vpos[i] << " ";
		return os << "]";
	}
private:
	vector<Pos> v;
};

map<Pos, size_t> bounds_single(const Map& m, const Vpos& s) {
	map<Pos, size_t> b;
	queue<pair<size_t, Pos>> q;
	for (size_t i = 0; i < s.size(); i++) {
		b[s[i]] = 0;
		q.push({0, s[i]});
	}
	while (!q.empty()) {
		auto [d, v] = q.front();
		q.pop();
		for (auto w : m.neighbors(v)) {
			if (!b.contains(w)) {
				b[w] = d+1;
				q.push({d+1, w});
			}
		}
	}
	return b;
}

bool dfs_all(
	const Map& m,
	const Vpos& p,
	const map<Pos, size_t>& b,
	size_t nmoves,
	size_t target
) {
	if (nmoves == target)
		return p.all_in_shelter(m);

	if (nmoves + p.bound(b) > target)
		return false;

	for (Step s : unit_steps)
		if (p.can_move(m, s))
			if (dfs_all(m, p.move_all(m, s), b, nmoves+1, target))
				return true;

	return false;
}

// We assume robots are each in a "sealed off" region, i.e. two robots
// can never meet. This is the case in all the example and inputs maps.
size_t solve(Map m) {
	Vpos robots = m.all_pos('@');
	Vpos shelters = m.all_pos('S');

	auto b = bounds_single(m, shelters);
	for (size_t target = 0; true; target++)
		if (dfs_all(m, robots, b, 0, target))
			return target;

	throw runtime_error("unsolvable");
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
