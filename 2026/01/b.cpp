#include "../lib.hpp"


int main() {
	string line;
	vector<pair<int, int>> c(1000);
	for (int i = 0; i < 1000; i++)
		c[i] = {0, i};
	while (getline(cin, line))
		c[stoi(line)].first++;
	sort(c.begin(), c.end());

	int i;
	for (i = 0; i < 1000; i++)
		if (c[i].first > 0)
			break;

	cout << c[i].second * c[i+1].second * c[i+2].second << endl;
}
