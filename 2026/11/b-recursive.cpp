#include "../lib.hpp"

class Instruction {
public:
	Instruction(const string& line) {
		size_t i;
		if (line[6] == 'a') {
			s = 1;
			string l = line.substr(12);
			i = min(l.find(' '), l.size());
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

	vector<long long> inv(long long x) const {
		long long inv = s * (x - a);
		if (x == inv) return {x};
		vector<long long> v;
		if (inrange(inv)) v.push_back(inv);
		if (!inrange(x)) v.push_back(x);
		return v;
	}

	friend ostream& operator<<(ostream& os, const Instruction& ins) {
		os << ins.a << " " << (ins.s == -1 ? "-" : "+") << " acc";
		if (ins.c != '*')
			os << " if " << ins.c << " " << ins.b;
		return os;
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

long long count(
	const vector<Instruction>& ins,
	int i,
	long long x
) {
	if (i < 0) return 1;
	long long s{0};
	for (auto y : ins[i].inv(x))
		s += count(ins, i-1, y);
	return s;
}

int main() {
	string line;
	vector<Instruction> ins;
	while (getline(cin, line))
		ins.push_back(line);

	cout << count(ins, ins.size()-1, 2026) << endl;
}
