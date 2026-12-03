#include "../lib.hpp"

int main() {
	Map m(cin);
	int sol{0};
	for (int i = 0; i < m.ncols; i++) {
		for (int j = 0; j < m.nrows; j++) {
			Pos tl(i, j);
			if (!m.in_bounds(tl) || m.at(tl) != '#')
				continue;
			for (int dx = 1; m.in_bounds(Pos(i+dx, j)); dx++) {
				for (int dy = 0; ; dy++) {
					Pos tr(i+dx, j+dy);
					Pos bl(i-dy, j+dx);
					Pos br(i+dx-dy, j+dy+dx);
					if (!m.in_bounds(tr) || !m.in_bounds(bl) || !m.in_bounds(br))
						break;
					if (m.at(tr) == '#' && m.at(bl) == '#' && m.at(br) == '#')
						sol++;
				}
			}
		}
	}
	cout << sol << endl;
}
