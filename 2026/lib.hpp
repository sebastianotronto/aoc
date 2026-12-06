#include <algorithm>
#include <charconv>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>
using namespace std;


// Parsing utilities

template<typename T>
T parse_single_token(string_view t) {
	if constexpr (same_as<T, string>)
		return string{t};
	if constexpr (same_as<T, char>)
		return t[0];

	// Assuming numeric type
	T x;
	from_chars(t.data(), t.data() + t.size(), x);
	return x;
}

template<typename T>
T parse_single_char(char c) {
	if constexpr (same_as<T, char>)
		return c;

	// Assuming integer type
	return static_cast<T>(c) - static_cast<T>('0');
}

template<typename T>
vector<T> parse_tokens(const string_view s, const string& delim = ",") {
	vector<T> v{};
	if (delim == "") {
		for (auto c : s)
			v.push_back(parse_single_char<T>(c));
	} else {
		for (auto p : s | views::split(delim)) {
			string_view t{p.begin(), p.end()};
			v.push_back(parse_single_token<T>(t));
		}
	}
	return v;
}


// Map utilities (not map as std::map<>, the other kind)

class Step {
public:
	int dx;
	int dy;

	constexpr Step(int x, int y) : dx{x}, dy{y} {}
	constexpr Step(pair<int, int> p) : dx{p.first}, dy{p.second} {}
	constexpr Step(char c) : Step(char_to_pair(c)) {}

	bool operator==(Step s) const { return s.dx == dx && s.dy == dy; }
	Step operator+(Step s) const { return Step{dx + s.dx, dy + s.dy}; }
	Step operator-(Step s) const { return Step{dx - s.dx, dy - s.dy}; }
	Step& operator+=(Step s) { return *this = *this + s; }
	Step& operator-=(Step s) { return *this = *this - s; }

	Step operator*(int a) { return Step{a*dx, a*dy}; }
	friend Step operator*(int a, Step s) { return s * a; }
	Step& operator*=(int a) { return *this = *this * a; }

	friend ostream& operator<<(ostream& os, const Step& s) {
		return os << "Step(" << s.dx << ", " << s.dy << ")";
	}

private:
	static constexpr Step char_to_pair(char c) {
		vector u{'u', 'U', '^', 'n', 'N'};
		vector d{'d', 'D', 'v', 's', 'S'};
		vector r{'r', 'R', '>', 'e', 'E'};
		vector l{'l', 'L', '<', 'w', 'W'};

		if (ranges::contains(u, c)) return {0, 1};
		if (ranges::contains(d, c)) return {0, -1};
		if (ranges::contains(r, c)) return {1, 0};
		if (ranges::contains(l, c)) return {-1, 0};
		return {0, 0};
	}
};

constexpr Step UP = Step('^');
constexpr Step DOWN = Step('v');
constexpr Step RIGHT = Step('>');
constexpr Step LEFT = Step('<');
constexpr array<Step, 4> unit_steps{UP, DOWN, RIGHT, LEFT};

class Pos {
public:
	int x;
	int y;

	constexpr Pos(int a = 0, int b = 0) : x{a}, y{b} {}
	constexpr Pos(pair<int, int> p) : x{p.first}, y{p.second} {}

	bool operator==(Pos p) const { return p.x == x && p.y == y; }
	bool operator<(Pos p) const { return x < p.x || (x == p.x && y < p.y); }
	Pos operator+(Step s) const { return Pos{x + s.dx, y + s.dy}; }
	Pos operator-(Step s) const { return Pos{x - s.dx, y - s.dy}; }
	Step operator-(Pos p) const { return Step{x - p.x, y - p.y}; }
	Pos& operator+=(Step s) { return *this = *this + s; }
	Pos& operator-=(Step s) { return *this = *this - s; }

	friend ostream& operator<<(ostream& os, const Pos& p) {
		return os << "Pos(" << p.x << ", " << p.y << ")";
	}
};

constexpr Pos ErrPos(999999999, 999999999);

class Map {
public:
	size_t nrows;
	size_t ncols;
	char wall;

	Map(istream& is, char w = '#') : nrows{0}, ncols{0}, wall{w} {
		string line;
		for (nrows = 0; getline(is, line); nrows++)
			data.push_back(line);
		ncols = data[0].length();
	}

	void print() const {
		for (auto line : data)
			cout << line << endl;
	}

	char at(Pos p) const {
		return in_bounds(p) ? data[p.x][p.y] : wall;
	}

	char& operator[](Pos p) {
		// Allows edit, crashes on out-of-bounds
		return data[p.x][p.y];
	}

	Pos any_pos(char c) const {
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				if (data[i][j] == c)
					return Pos(i, j);
		return ErrPos;
	}

	vector<Pos> all_pos(char c) const {
		vector<Pos> v{};
		for (size_t i = 0; i < nrows; i++)
			for (size_t j = 0; j < ncols; j++)
				if (data[i][j] == c)
					v.push_back(Pos(i, j));
		return v;
	}

	bool in_bounds(Pos p) const {
		return p.x >= 0 && p.x < nrows && p.y >= 0 && p.y <= ncols;
	}

	bool can_move(Pos p, Step s) const {
		return at(p+s) != wall;
	}

	vector<Pos> neighbors(Pos p, bool include_diag = false) const {
		vector<Pos> v;
		for (auto s : {UP, DOWN, RIGHT, LEFT})
			if (can_move(p, s))
				v.push_back(p+s);

		if (include_diag)
			for (auto s : {UP+RIGHT, UP+LEFT, DOWN+RIGHT, DOWN+LEFT})
				if (can_move(p, s))
					v.push_back(p+s);

		return v;
	}

private:
	vector<string> data;
};


// Graphs

class EdgeTo {
public:
	size_t node;
	long long int weight;
};

class Graph {
public:
	vector<vector<EdgeTo>> edges;

	Graph() : edges{} {}

	size_t add_node() { // Returns id of new node
		size_t id = edges.size();
		edges.push_back({});
		return id;
	}

	void add_edge(size_t from, EdgeTo edge) {
		edges[from].push_back(edge);
	}

	void add_edge(size_t from, size_t to, long long int weight = 0) {
		edges[from].push_back(EdgeTo{to, weight});
	}

	vector<size_t> neighbors(size_t from) const {
		auto to_only = views::transform(&EdgeTo::node);
		return ranges::to<vector>(edges.at(from) | to_only);
	}
};

template<typename NodeData>
class GraphWithData : public Graph {
public:
	size_t add_node(NodeData data) {
		size_t id = Graph::add_node();
		node_data.push_back(data);
		return id;
	}

	vector<NodeData> node_data;
};
