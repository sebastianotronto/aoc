#include "../lib.hpp"

using V = Vector<Rational, 2>;

LinearSystem<Rational, V> parse_input() {
	LinearSystem<Rational, V> linsys;

	string line;
	while (getline(cin, line)) {
		size_t i = line.find(' ');
		string id1 = line.substr(0, i);

		vector<int> xy;
		string t, id2, id3;
		size_t u, v;
		int j, x, y;
		switch (line[i+4]) {
		case 'a':
			xy = parse_tokens<int>(line.substr(i+7));
			linsys.add_equation({{id1, 1}}, V(array{xy[0], xy[1]}));
			break;
		case 'b':
			t = line.substr(i+12);
			u = t.find(' ');
			id2 = t.substr(0, u);
			id3 = t.substr(u+5);
			linsys.add_equation({{id1, 2}, {id2, -1}, {id3, -1}}, V());
			break;
		default:
			u = line.substr(i+4).find(',');
			j = line[i+4] == '+' ? 1 : 0;
			x = stoi(line.substr(i+4+j, u-j));
			v = line.substr(i+4+u+1).find(' ');
			j = line[i+4+u+1] == '+' ? 1 : 0;
			y = stoi(line.substr(i+4+u+1+j, v-j));
			id2 = line.substr(i+4+u+1+v+6);
			linsys.add_equation({{id1, 1}, {id2, -1}}, V(array{x, y}));
		}
	}

	return linsys;
}

int main() {
	auto linsys = parse_input();
	auto s = linsys.solve(); // See ../lib.hpp

	cout << s["SHOVEL"][0].n << "," << s["SHOVEL"][1].n << endl;
	cout << s["X"][0].n << "," << s["X"][1].n << endl;
}
