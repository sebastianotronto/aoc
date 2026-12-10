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

	vector<bool> operator-(const Vpos& other) const {
		vector<bool> b(size());
		for (size_t i = 0; i < size(); i++)
			b[i] = v[i] != other[i];
		return b;
	}

	bool all_in_shelter(const Map& m) const {
		for (auto r : v)
			if (m.at(r) != 'S')
				return false;
		return true;
	}

	Vpos move_all(const Map& m, Step s) const {
		Vpos w = *this;
		w.move_all_inplace(m, s);
		return w;
	}

	bool can_move(const Map& m, Step s) const {
		return move_all(m, s) != *this;
	}

	pair<Vpos, size_t> all_the_way(const Map& m, Step s) const {
		if (!can_move(m, s))
			return {*this, 0};
		Vpos w = move_all(m, s);
		auto d = *this - w;
		size_t i;
		for (i = 1; w.can_move(m, s) && w.can_only_move_along(m, s, d); i++)
			w.move_all_inplace(m, s);
		return {w, i};
	}

	size_t bound(const map<Pos, size_t>& d) const {
		size_t b{0};
		for (auto r : v)
			b = max(b, d.at(r));
		return b;
	}

	friend ostream& operator<<(ostream& os, const Vpos& vpos) {
		os << "[ ";
		for (size_t i = 0; i < vpos.size(); i++)
			os << vpos[i] << " ";
		return os << "]";
	}
private:
	vector<Pos> v;

	void move_all_inplace(const Map& m, Step s) {
		for (size_t i = 0; i < size(); i++)
			v[i] = m.can_move(v[i], s) ? v[i] + s : v[i];
	}

	bool can_only_move_along(const Map& m, Step s, const vector<bool>& d) const {
		for (auto t : unit_steps)
			for (size_t i = 0; i < size(); i++)
				if (d[i] && t != s && t != -s && m.can_move(v[i], t))
					return false;
		return true;
	}
};

// We assume robots are each in a "sealed off" region, i.e. two robots
// can never meet. This is the case in all the example and inputs maps.
size_t solve(Map m) {
	Vpos shelters = m.all_pos('S');
	using Elem = pair<size_t, Vpos>;
	priority_queue<Elem, vector<Elem>, greater<Elem>> pq;
	pq.push({0, m.all_pos('@')});
	while (!pq.empty()) {
		auto [d, p] = pq.top();
		pq.pop();
cout << "|--- at " << p << " with d = " << d << endl;
if (d>5)return inf;
		if (p == shelters)
			return d;
		for (Step s : unit_steps) {
			auto [q, n] = p.all_the_way(m, s);
			if (n != 0)
{
cout << " moved " << p << " all the way by " << s << " got " << n << " " << q << endl;
				pq.push({d+n, q});
}
		}
	}
cout << ":(\n";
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
cout << sol << "\n";
return 0;
		} else {
			oss << line << "\n";
		}
	}
	auto is = istringstream(oss.str());
	sol *= solve(Map(is));

	cout << sol << endl;
}
