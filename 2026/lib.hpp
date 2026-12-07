#include <algorithm>
#include <charconv>
#include <cmath>
#include <concepts>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stdexcept>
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


// Algebra

class Rational {
public:
	int n;
	int d;

	Rational(int nn = 0, int dd = 1) : n{nn}, d{dd} {
		if (dd == 0)
			throw runtime_error("Constructing Rational with d = 0");
		if (dd < 0) {
			n = -n;
			d = -d;
		}
		auto g = gcd(n, d);
		n /= g;
		d /= g;
	}

	auto operator==(Rational r) const { return n*r.d == r.n*d; }
	Rational operator-() const { return Rational(-n, d); }
	Rational operator+(Rational r) const {
		return Rational(n*r.d + r.n*d, d*r.d);
	}
	Rational operator-(Rational r) const { return *this + (-r); }
	Rational operator*(Rational r) const {
		return Rational(n*r.n, d*r.d);
	}
	Rational operator/(Rational r) const {
		if (r.n == 0)
			throw runtime_error("Dividing Rational by 0");
		return Rational(n*r.d, d*r.n);
	}

	Rational& operator+=(Rational r) { return *this = *this + r; }
	Rational& operator-=(Rational r) { return *this = *this - r; }
	Rational& operator*=(Rational r) { return *this = *this * r; }
	Rational& operator/=(Rational r) { return *this = *this / r; }

	double to_double() const { return (double)n / (double)d; }

	friend ostream& operator<<(ostream& os, const Rational& r) {
		return os << r.n << "/" << r.d;
	}
};

// TODO add requirements for T:
// basic arithmetic operations (which ones?)
// construct from int
template<typename T>
class LinearSystem {
public:
	LinearSystem() : a{}, b{}, var_to_col{}, col_to_var{} { }

	void add_equation(const map<string, T>& coeffs, T term) {
		vector<T> c(nvar());
		for (const auto& [name, coeff] : coeffs) {
			if (var_to_col.contains(name)) {
				c[var_to_col[name]] = coeff;
			} else {
				add_variable(name);
				c.push_back(coeff);
			}
		}
		a.push_back(c);
		b.push_back(term);
	}

	void reduce() {
		for (size_t i = 0; i < neqs(); i++) {
			// Find a non-zero coefficient and put it in (i,i)
			for (size_t j = i; j < neqs(); j++) {
				for (size_t k = i; k < nvar(); k++) {
					if (a[j][k] != 0) {
						swap_rows(i, j);
						swap_columns(i, k);
						goto nonzero_finished;
					}
				}
			}
			nonzero_finished:
			if (a[i][i] == 0) break; // All zeros

			// Normalize i-th row and reduces rows below it
			normalize_row(i);
			for (size_t j = i+1; j < neqs(); j++)
				reduce_row(i, j);
		}


		// Back substitution
		for (int i = neqs()-1; i >= 0; i--)
			for (int j = i-1; j >= 0; j--)
				reduce_row(i, j);

	}

	// Assumes the system has a unique solution
	map<string, T> solve() {
		map<string, T> s;
		reduce();
		for (size_t i = 0; i < neqs(); i++)
			s[col_to_var[i]] = b[i];
		return s;
	}

	size_t nvar() const { return var_to_col.size(); }
	size_t neqs() const { return a.size(); }

	friend ostream& operator<<(ostream& os, const LinearSystem<T>& r) {
		for (size_t i = 0; i < r.neqs(); i++) {
			for (size_t j = 0; j < r.nvar(); j++)
				os << r.a[i][j] << " ";
			os << "| " << r.b[i] << endl;
		}
		return os;
	}

private:
	vector<vector<T>> a;
	vector<T> b;
	map<string, size_t> var_to_col;
	map<size_t, string> col_to_var;

	void add_variable(string v) {
		size_t i = nvar();
		var_to_col[v] = i;
		col_to_var[i] = v;
		for (auto& v: a)
			v.push_back(0);
	}

	void swap_columns(size_t i, size_t j) {
		if (i == j) return;
		for (auto& v : a)
			swap(v[i], v[j]);
		swap(col_to_var[i], col_to_var[j]);
		swap(var_to_col[col_to_var[i]], var_to_col[col_to_var[j]]);
	}

	void swap_rows(size_t i, size_t j) {
		if (i == j) return;
		swap(a[i], a[j]);
		swap(b[i], b[j]);
	}

	void normalize_row(size_t i) {
		if (a[i][i] == 1) return;
		for (size_t j = i+1; j < nvar(); j++)
			a[i][j] /= a[i][i];
		b[i] /= a[i][i];
		a[i][i] = 1;
	}

	// Reduce row j (make a[j][i] = 0) using row i, assuming a[i][i] is 1.
	void reduce_row(size_t i, size_t j) {
		if (i >= nvar() || a[i][i] != 1 || a[j][i] == 0)
			return;

		for (size_t k = i+1; k < nvar(); k++)
			a[j][k] -= a[j][i] * a[i][k];
		b[j] -= a[j][i] * b[i];
		a[j][i] = 0;
	}
};

// Map utilities (not map as std::map<>, the other kind)

class Step {
public:
	int dx;
	int dy;

	constexpr Step(int x = 0, int y = 0) : dx{x}, dy{y} {}
	constexpr Step(pair<int, int> p) : dx{p.first}, dy{p.second} {}
	constexpr Step(char c) : Step(char_to_pair(c)) {}

	bool operator==(Step s) const { return s.dx == dx && s.dy == dy; }
	Step operator+(Step s) const { return Step{dx + s.dx, dy + s.dy}; }
	Step operator-(Step s) const { return Step{dx - s.dx, dy - s.dy}; }
	Step& operator+=(Step s) { return *this = *this + s; }
	Step& operator-=(Step s) { return *this = *this - s; }

	Step operator*(int a) { return Step{a*dx, a*dy}; }
	friend Step operator*(int a, Step s) { return s * a; }
	Step operator/(int a) { return Step{dx/a, dy/a}; } // Integer division only
	Step& operator*=(int a) { return *this = *this * a; }
	Step& operator/=(int a) { return *this = *this / a; }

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

template<typename NodeId = int, typename Weight = size_t>
class EdgeTo {
public:
	NodeId to;
	Weight w;
};

template<
	typename NodeId = int,
	typename EdgeWeight = size_t
>
class Graph {
public:
	map<NodeId, vector<EdgeTo<NodeId, EdgeWeight>>> edges;

	Graph() : edges{} {}

	void add_edge(NodeId from, NodeId to, EdgeWeight w = 0) {
		edges[from].push_back(EdgeTo{to, w});
	}

	bool contains_node(NodeId id) const {
		return edges.contains(id);
	}

	size_t size() const {
		return edges.size();
	}

	const vector<EdgeTo<NodeId, EdgeWeight>>& edges_from(NodeId from) const {
		return edges.at(from);
	}
};
