#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

/* se verifica daca exista un astfel de graf, functia merge
doar daca e sortat*/
bool check_possible(const vector<pair<int, int>>& v, int n) {
	if (v[0].second != 0 || v[0].first != 1) {
		return false;
	}
	for (int i = 1; i < n; i++) {
		if (v[i].second > v[i - 1].second + 1 || v[i].second == 0) {
			return false;
		}
	}
	return true;
}

// comparator custom pentru a sorta dupa distanta
bool custom_comparator(pair<int, int>& a, pair<int, int>& b) {
	return a.second < b.second;
}

int main() {
	int n, m = 0;
	vector<pair<int, int>> v;
	vector<pair<int, int>> ans;
	ifstream cin("p1.in");
	ofstream cout("p1.out");

	cin >> n;
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		v.push_back({i + 1, x});
	}
	sort(v.begin(), v.end(), custom_comparator);
	if (!check_possible(v, n)) {
		cout << -1 << "\n";
		return 0;
	}
	ans.push_back({1, v[1].first});
	int last = 1;
	for (int i = 2; i < n; i++) {
		if (v[i].second == v[i - 1].second) {
			ans.push_back({last, v[i].first});
		} else {
			ans.push_back({v[i - 1].first, v[i].first});
			last = v[i - 1].first;
		}
	}
	cout << ans.size() << "\n";
	for (auto it : ans) {
		cout << it.first << " " << it.second << "\n";
	}
	cin.close();
	cout.close();
}
