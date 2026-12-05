#include "../lib.hpp"

using ull = unsigned long long;

vector<ull> to_digits(ull x, ull b = 10) {
	vector<ull> v{};
	while (x != 0) {
		v.insert(v.begin(), x % b);
		x /= b;
	}
	return v;
}

ull from_digits(const vector<ull>& v, ull b = 10) {
	ull r{0};
	for (auto x : v)
		r = b * r + x;
	return r;
}

ull append(ull a, ull x) { return 10 * x + a; }
ull multiply(ull a, ull x) { return a * x; }
ull divide(ull a, ull x) { return x / a; }
ull replace(ull a, ull b, ull x) {
	if (x == 0 && a == 0)
		return b;

	auto v = to_digits(x);
	for (auto& x : v)
		if (x == a)
			x = b;
	return from_digits(v);
}
ull oct(ull x) { return from_digits(to_digits(x, 8)); }
ull backspace(ull x) { return x / 10; }

ull apply(const string& s, ull x) {
	if (s.size() == 3) {
		return append(s[1] - '0', x);
	} else if (s[1] == '*') {
		return multiply(s[2] - '0', x);
	} else if (s[1] == '/') {
		return divide(s[2] - '0', x);
	} else if (s[2] == '-') {
		return replace(s[1] - '0', s[4] - '0', x);
	} else if (s[1] == 'o') {
		return oct(x);
	} else {
		return backspace(x);
	}
}

int main() {
	string line;
	getline(cin, line);
	vector<string> ops{};
	for (auto t : line | views::split(' '))
		ops.push_back(string(t.begin(), t.end()));

	set<ull> s{0}, t{};
	while (!s.empty()) {
		for (auto x : s)
			t.insert(x);
		s.clear();

		for (auto x : t) {
			for (auto op : ops) {
				ull y = apply(op, x);
				if (y <= 9999 && !t.contains(y))
					s.insert(y);
			}
		}
	}

	ull sum{0};
	for (ull x : t)
		sum += x;
	cout << sum << endl;
}
