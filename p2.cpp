#include <bits/stdc++.h>
using namespace std;

const int dx[] = {-1, 0, 1, 0};
const int dy[] = {0, 1, 0, -1};

void read_matrix(vector<vector<int>>& mat, int n, int m, ifstream& fin) {
	for (int i = 0; i < n; i++) {
		vector<int> row;
		for (int j = 0; j < m; j++) {
			int x;
			fin >> x;
			row.push_back(x);
		}
		mat.push_back(row);
	}
}

int fill(vector<vector<int>>& mat, vector<vector<int>>& viz, int n, int m,
		 int min_val, int curr_i, int curr_j, int k, int &area) {
	viz[curr_i][curr_j] = 1;
	for (int i = 0; i < 4; i++) {
		int potential_i = curr_i + dx[i];
		int potential_j = curr_j + dy[i];
		if (potential_i >= 0 && potential_i < n
			&& potential_j >= 0 && potential_j < m) {
			if (mat[potential_i][potential_j] - min_val <= k
				&& !viz[potential_i][potential_j]
				&& mat[potential_i][potential_j] >= min_val) {
					area++;
					fill(mat, viz, n, m, min_val, potential_i, potential_j, k, area);
				}
		}
	}
	return 1;
}

void unfill(vector<vector<int>>& mat, vector<vector<int>>& viz,
			int n, int m, int curr_i, int curr_j) {
	viz[curr_i][curr_j] = 0;
	for (int i = 0; i < 4; i++) {
		int new_i = curr_i + dx[i];
		int new_j = curr_j + dy[i];
		if (new_i >= 0 && new_i < n && new_j >= 0 && new_j < m) {
			if (viz[new_i][new_j]) {
				unfill(mat, viz, n, m, new_i, new_j);
			}
		}
	}
}

int get_answer(vector<vector<int>>& mat, int n, int m, int k) {
	int ans = 1;
	vector<vector<int>> viz;
	for (int i = 0; i < n; i++) {
		vector<int> row(m);
		viz.push_back(row);
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			int candidate = 1;

			fill(mat, viz, n, m, mat[i][j], i, j, k, candidate);
			ans = max(ans, candidate);
			unfill(mat, viz, n, m, i, j);
		}
	}
	return ans;
}

int main() {
    int n, m;
    long long k;
	ifstream fin("p2.in");
	ofstream fout("p2.out");
	vector<vector<int>> matrix;

	fin >> n >> m >> k;

	read_matrix(matrix, n, m, fin);

	fout << get_answer(matrix, n, m, k) << "\n";

	fin.close();
	fout.close();
    return 0;
}
