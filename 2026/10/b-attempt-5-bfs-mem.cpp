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

	friend ostream& operator<<(ostream& os, const Vpos& vpos) {
		os << "[ ";
		for (size_t i = 0; i < vpos.size(); i++)
			os << vpos[i] << " ";
		return os << "]";
	}
private:
	vector<Pos> v;
};

// We assume robots are each in a "sealed off" region, i.e. two robots
// can never meet. This is the case in all the example and inputs maps.
size_t solve(Map m) {
	Vpos robots = m.all_pos('@');
	Vpos shelters = m.all_pos('S');
	queue<pair<size_t, Vpos>> pq;
	set<Vpos> mem;
	pq.push({0, robots});
	mem.insert(robots);
size_t oldd = 0;
	while (!pq.empty()) {
		auto [d, p] = pq.front();
if (d > oldd){
cout << "depth " << d << endl;
oldd=d;
}
		pq.pop();
		if (p == shelters)
			return d;
		for (Step s : unit_steps) {
			if (p.can_move(m, s)) {
				Vpos q = p.move_all(m, s);
				if (!mem.contains(q)) {
					if (mem.size() < MEMSIZE)
						mem.insert(q);
					pq.push({d+1, q});
				}
			}
		}
	}
	return inf;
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
cout << "done map\n";
		} else {
			oss << line << "\n";
		}
	}
	auto is = istringstream(oss.str());
	sol *= solve(Map(is));

	cout << sol << endl;
}
