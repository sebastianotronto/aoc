#include "../lib.hpp"

int main() {
	string line;
	vector<pair<int, int>> c(1000);
	for (int i = 0; i < 1000; i++)
		c[i] = {0, i};
	while (getline(cin, line))
		c[stoi(line)].first++;
	sort(c.begin(), c.end());
	
	cout << c[999].second * c[998].second * c[997].second << endl;
}
