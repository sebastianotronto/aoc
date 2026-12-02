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

	vector<int> count(s.size());
	for (auto x : p)
		count[m[x]]++;

	int c = 0, sol = 6*count[0];
	string ns = "vbgyo";
	for (auto x : ns) {
		int cc = m[x];
		int n = count[cc];
		if (n > 0) {
			sol += d(c, cc) + 6*(n - 1);
			c = cc;
		}
	}

	cout << sol << endl;
}
