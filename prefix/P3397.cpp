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
        for(int x = x_s - 1; x < x_e; ++x) {
            for(int y = y_s - 1; y < y_e; ++y) {
                ground[x][y]++;
            }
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