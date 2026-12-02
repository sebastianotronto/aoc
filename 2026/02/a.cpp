#include "../lib.hpp"

constexpr string s = "roygbv";

int d(int a, int b) {
	return a < b ? b - a : s.size() + b - a;
}

int main() {
	map<char, int> m;
	for (int i = 0; i < s.size(); i++)
		m[s[i]] = i;

	string p;
	getline(cin, p);

	int c = 0, sol = 0;
	for (auto x : p) {
		int cc = m[x];
		sol += d(c, cc);
		c = cc;
	}

	cout << sol << endl;
}
