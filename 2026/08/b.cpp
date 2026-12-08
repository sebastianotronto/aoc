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

string next_block(const string& seed, size_t i) {
	string s = seed.substr(i, i+1);
	reverse(s.begin(), s.end());
	return s;
}

int main() {
	auto [seed, start, len] = parse_input();
	start += 100000000000000LL;
	constexpr size_t max_try{30000000};
	size_t total_len{seed.size()};
	size_t i{0};
	for (; total_len + i + 1 < start; i++) {
		if (seed.size() < max_try)
			seed += next_block(seed, i);
		total_len += i+1;
	}

	size_t start_in_block = start - total_len - 1;
	string s = next_block(seed, i);
	if (start_in_block + len > s.size())
		s += next_block(seed, i+1);
	cout << s.substr(start_in_block, len) << endl;
}
