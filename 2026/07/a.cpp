#include "../lib.hpp"

tuple<
	map<string, Pos>, // Positions
	vector<tuple<string, Step, string>>, // "From" instructions 1 + 2 -> 3
	vector<tuple<string, string, string>> // "Between" instructions
> parse_input() {
	map<string, Pos> p; // Positions
	vector<tuple<string, Step, string>> f; // "From" instructions 1 + 2 -> 3
	vector<tuple<string, string, string>> b; // "Between" instructions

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
			p[id1] = Pos(xy[0], xy[1]);
			break;
		case 'b':
			t = line.substr(i+12);
			u = t.find(' ');
			id2 = t.substr(0, u);
			id3 = t.substr(u+5);
			b.push_back({id2, id1, id3});
			if (!p.contains(id1)) p[id1] = ErrPos;
			if (!p.contains(id2)) p[id2] = ErrPos;
			if (!p.contains(id3)) p[id3] = ErrPos;
			break;
		default:
			u = line.substr(i+4).find(',');
			j = line[i+4] == '+' ? 1 : 0;
			x = stoi(line.substr(i+4+j, u-j));
			v = line.substr(i+4+u+1).find(' ');
			j = line[i+4+u+1] == '+' ? 1 : 0;
			y = stoi(line.substr(i+4+u+1+j, v-j));
			id2 = line.substr(i+4+u+1+v+6);
			f.push_back({id2, Step(x, y), id1});
			if (!p.contains(id1)) p[id1] = ErrPos;
			if (!p.contains(id2)) p[id2] = ErrPos;
		}
	}

	return {p, f, b};
}

void update_f(string from, Step step, string to, map<string, Pos>& p) {
	if (p[from] != ErrPos) {
		p[to] = p[from] + step;
		return;
	}
	if (p[to] != ErrPos)
		p[from] = p[to] - step;
}

void update_b(string l, string m, string r, map<string, Pos>& p) {
	if (p[l] != ErrPos && p[r] != ErrPos) {
		p[m] = Pos((p[l].x + p[r].x) / 2, (p[l].y + p[r].y) / 2);
		return;
	}
	if (p[l] != ErrPos && p[m] != ErrPos) {
		p[r] = p[m] + (p[m] - p[l]);
		return;
	}
	if (p[r] != ErrPos && p[m] != ErrPos)
		p[l] = p[m] + (p[m] - p[r]);
}

int main() {
	auto [p, f, b] = parse_input();

	while (p["SHOVEL"] == ErrPos) {
		for (const auto& [from, step, to] : f)
			update_f(from, step, to, p);
		for (const auto& [l, m, r] : b)
			update_b(l, m, r, p);
	}

	cout << p["SHOVEL"].x << "," << p["SHOVEL"].y << endl;
}
