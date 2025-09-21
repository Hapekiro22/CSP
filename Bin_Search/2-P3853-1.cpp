#include<iostream>
#include<vector>
#include<stdio.h>   

using namespace std;

int main() {

    long long l, n, k;
    cin >> l >> n >> k;

    vector<long long> D(n + 1);
    long long maxD = 0, minD = l;
    for(long long i = 0; i < n; ++i) {
        scanf("%lld", &D[i]);
        maxD = max(maxD, D[i] - (i == 0 ? 0 : D[i - 1]));
        minD = min(minD, D[i] - (i == 0 ? 0 : D[i - 1]));
    }
    D[n] = l;

    vector<long long> S(n);
    for(long long i = 0; i < n; ++i) {
        S[i] = D[i] - (i == 0 ? 0 : D[i - 1]);
    }

    long long left = minD, right = maxD, mid;
    
    // 注意0的情况
    while(left <= right) {
        mid = (left + right) / 2;
        if(!mid)
        {
            cout << "1" << endl;
            return 0;
        }

        long long count = 0, last = 0, i = 0;
        for(long long s : S) {
            if(s > mid) {
                count += s / mid;
                if(s % mid == 0) {
                    count--;
                }
            }
        }

        if(count > k) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    cout << left << endl;
    return 0;
}