#include <iostream>
#include <vector>

using namespace std;

int main() {

    long long l, n, m;
    cin >> l >> n >> m;

    vector<long long> D(n + 1);
    for (long long i = 0; i < n; ++i) {
        cin >> D[i];
    }
    D[n] = l;

    // 定步长近似跨越实现: 选择性位置更新
    long long left = 1, right = l;
    while (left <= right) {
        long long mid = (left + right) / 2;

        long long count = 0, last = 0;
        for(long long i = 0; i <= n; ++i) {
            if(D[i] - last < mid) {
                count++;
            } else {
                last = D[i];
            }
        }

        if(count > m) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    cout << right << endl;
    return 0;
}