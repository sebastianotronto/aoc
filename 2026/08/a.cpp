#include "../lib.hpp"

tuple<string, size_t, size_t> parse_input() {
	string line;
	getline(cin, line);
	string seed = line.substr(6);
	getline(cin, line);
	int start = stoll(line.substr(16));
	getline(cin, line);
	int len = stoll(line.substr(17));
	return {seed, start, len};
}

int main() {
	auto [seed, start, len] = parse_input();
	for (size_t i = 0; seed.size() < start + len; i++) {
		auto s = seed.substr(i, i+1);
		reverse(s.begin(), s.end());
		seed += s;
	}
	cout << seed.substr(start-1, len) << endl;
}
