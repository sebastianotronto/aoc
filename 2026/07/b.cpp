#include "../lib.hpp"

LinearSystem<Rational> parse_input() {
	LinearSystem<Rational> linsys;

	string line;
	while (getline(cin, line)) {
		size_t i = line.find(' ');
		string id1 = line.substr(0, i);

		vector<int> xy;
		map<string, Rational> cx, cy;
		string t, id2, id3;
		size_t u, v;
		int j, x, y;
		switch (line[i+4]) {
		case 'a':
			xy = parse_tokens<int>(line.substr(i+7));
			cx.clear();
			cy.clear();
			cx[id1 + ".x"] = cy[id1 + ".y"] = 1;
			linsys.add_equation(cx, xy[0]);
			linsys.add_equation(cy, xy[1]);
			break;
		case 'b':
			t = line.substr(i+12);
			u = t.find(' ');
			id2 = t.substr(0, u);
			id3 = t.substr(u+5);
			cx.clear();
			cy.clear();
			cx[id1 + ".x"] = cy[id1 + ".y"] = 2;
			cx[id2 + ".x"] = cy[id2 + ".y"] = -1;
			cx[id3 + ".x"] = cy[id3 + ".y"] = -1;
			linsys.add_equation(cx, 0);
			linsys.add_equation(cy, 0);
			break;
		default:
			u = line.substr(i+4).find(',');
			j = line[i+4] == '+' ? 1 : 0;
			x = stoi(line.substr(i+4+j, u-j));
			v = line.substr(i+4+u+1).find(' ');
			j = line[i+4+u+1] == '+' ? 1 : 0;
			y = stoi(line.substr(i+4+u+1+j, v-j));
			id2 = line.substr(i+4+u+1+v+6);
			cx.clear();
			cy.clear();
			cx[id1 + ".x"] = cy[id1 + ".y"] = 1;
			cx[id2 + ".x"] = cy[id2 + ".y"] = -1;
			linsys.add_equation(cx, x);
			linsys.add_equation(cy, y);
		}
	}

	return linsys;
}

int main() {
	auto linsys = parse_input();
	auto s = linsys.solve(); // See ../lib.hpp

	cout << s["SHOVEL.x"].n << "," << s["SHOVEL.y"].n << endl;
	cout << s["X.x"].n << "," << s["X.y"].n << endl;
}
