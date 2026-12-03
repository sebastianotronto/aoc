#include "../lib.hpp"

int main() {
	Map m(cin);
	int sol{0};
	for (int i = 0; i < m.ncols; i++) {
		for (int j = 0; j < m.nrows; j++) {
			Pos tl(i, j);
			if (!m.in_bounds(tl) || m.at(tl) != '#')
				continue;
			for (int l = 1; m.in_bounds(Pos(i+l, j+l)); l++) {
				Pos tr(i+l, j);
				Pos bl(i, j+l);
				Pos br(i+l, j+l);
				if (m.at(tr) == '#' && m.at(bl) == '#' && m.at(br) == '#')
					sol++;
			}
		}
	}
	cout << sol << endl;
}
