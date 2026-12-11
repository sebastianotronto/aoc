#include "../lib.hpp"

class Instruction {
public:
	Instruction(const string& line) {
		size_t i;
		if (line[6] == 'a') {
			s = 1;
			string l = line.substr(12);
			i = min(l.find(' '), l.size()-12);
			a = stoll(l.substr(0, i));
			i += 12;
		} else {
			s = -1;
			string l = line.substr(6);
			i = l.find(' ');
			a = stoll(l.substr(0, i));
			i += 12;
		}
		if (i == line.size()) {
			c = '*';
		} else {
			c = line[i+8];
			b = stoll(line.substr(i+10));
		}
	}

	long long operator()(long long acc) const {
		return inrange(acc) ? a + s * acc : acc;
	}

private:
	long long a;
	long long s;
	long long b;
	char c;

	bool inrange(long long x) const {
		switch (c) {
		case '<': return x < b;
		case '>': return x > b;
		default: return true;
		}
	}
};

int main() {
	string line;
	long long acc = 2026;
	while (getline(cin, line))
		acc = Instruction(line)(acc);

	cout << acc << endl;
}
