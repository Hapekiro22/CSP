#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    const long long offset = 2000;
    const long long size = 2 * offset + 1;
    vector<vector<int>> field(size, vector<int>(size, 0));

    for(int i = 0; i < n; i++) {
        long long x_1, y_1, x_2, y_2;
        cin >> x_1 >> y_1 >> x_2 >> y_2;
        //cout << "x1: " << x_1 << ", y1: " << y_1 << ", x2: " << x_2 << ", y2: " << y_2 << endl;
        for(long long y = y_2 + offset; y < y_1 + offset; ++y) {
            //cout << "y: " << y - offset << endl;
            field[x_1 + offset][y] += 1;
            field[x_2 + offset][y] += -1;   // 注意如果终点重复不能直接赋值为-1
        }
    }

    long long s = 0;
    for(long long y = 0; y < size; ++y) {
        long long start = 0, end = -1;
        int mark = 0;
        long long covered = 0;

        for(long long x = 0; x < size; ++x) {
            mark += field[x][y];
            if(mark > 0) {
                covered++;
            }
        }
        if(covered)
        //cout << "y: " << y - offset << ", covered: " << covered << endl;
        s += covered;
    }

    cout << s << endl;
    return 0;
}