// 记录区间起点和终点, 起点+1, 终点-1
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;  

    vector<vector<int>> ground(n, vector<int>(n, 0));

    for(int i = 0; i < m; ++i) {
        int x_s, y_s, x_e, y_e;
        cin >> x_s >> y_s >> x_e >> y_e;
        ground[x_s - 1][y_s - 1]++;
        if(x_e < n) {
            ground[x_e][y_s - 1]--;
        }
        if(y_e < n) {
            ground[x_s - 1][y_e]--;
        }
        if(x_e < n && y_e < n) {
            ground[x_e][y_e]++;
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 1; j < n; ++j) {
            ground[i][j] += ground[i][j - 1];
        }
    }
    for(int j = 0; j < n; ++j) {
        for(int i = 1; i < n; ++i) {
            ground[i][j] += ground[i - 1][j];
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            cout << ground[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}