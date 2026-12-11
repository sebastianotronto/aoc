#include "../lib.hpp"

constexpr size_t inf = 999999999999;
constexpr size_t MEMLIM = 2000000;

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

	vector<Vpos> move_back(const Map&m, Step s) const {
		vector<Vpos> r{Vpos(0)}, t;
		for (size_t i = 0; i < size(); i++) {
			bool bw = m.can_move(v[i], -s);
			bool fw = m.can_move(v[i], s);
			for (auto x : r) {
				if (fw && !bw)
					return {};
				if (bw)
					t.push_back(x + (v[i] - s));
				if (!fw)
					t.push_back(x + v[i]);
			}
			r = t;
			t.clear();
		}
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

	Vpos operator+(Pos p) const {
		Vpos w(size()+1);
		for (size_t i = 0; i < size(); i++)
			w[i] = v[i];
		w[size()] = p;
		return w;
	}
};

pair<set<Vpos>, size_t> bfs(const Map& m, Vpos p, Vpos stop) {
	set<Vpos> a, b{p}, c;
	size_t i = 0;
	while (!b.contains(stop)) {
		for (auto q : b) {
			for (auto s : unit_steps) {
				for (auto r : q.move_back(m, s)) {
					if (!a.contains(r) && !b.contains(r))
						c.insert(r);
					if (c.size() >= MEMLIM)
						goto end;
				}
			}
		}
		a = b;
		b = c;
		c.clear();
		i++;
	}
	end:
cout << "bw done depth " << i << ", found " << b.size() << endl;
	return {b, i};
}

bool dfs(const Map& m, const Vpos& p, const set<Vpos>& t, size_t stop) {
	if (stop == 0)
		return t.contains(p);

	for (auto s : unit_steps)
		if (p.can_move(m, s))
			if (dfs(m, p.move_all(m, s), t, stop-1))
				return true;
	return false;
}

// Two-way search: BFS from end, then IDA from source
size_t solve(Map m) {
	Vpos robots = m.all_pos('@');
	Vpos shelters = m.all_pos('S');

	auto [target, tlen] = bfs(m, shelters, robots);
cout << "target len " << tlen << " (" << target.size() << " positions)\n";
	for (size_t i = 0; true; i++)
{
cout << "dfs depth " << i << endl;
		if (dfs(m, robots, target, i))
{
cout << "Found sol: " << tlen + i << endl;
			return tlen + i;
}
if (i>14)break;
}
cout << "not found" << endl;
return 0;
	unreachable();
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
