#include "../lib.hpp"

constexpr string s = "roygbv";

bool isrep(const string& s, size_t n) {
	string p = s.substr(0, n);
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] != '?') {
			if (p[i%n] == '?')
				p[i%n] = s[i];
			if (s[i] != p[i%n])
				return false;
		}
	}
	return true;
}

size_t findrep(const string& line) {
	for (size_t n = 1; n < line.size(); n++)
		if (isrep(line, n))
			return n;
	return line.size();
}

int main() {
	string line, bigline;
	size_t tot{0};
	while (getline(cin, line))
		bigline += line;
	cout << findrep(bigline) << endl;
}
