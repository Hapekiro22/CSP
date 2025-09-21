#include <iostream>
#include <vector>

using namespace std;

int main() {

    int n;
    vector<vector<int>> mines;
    cin >> n;
    mines.resize(n, vector<int>(1));
    for(int i = 0; i < n; i++) {
        cin >> mines[i][0];
    }

}
