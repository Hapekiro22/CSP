#include <iostream>
#include <vector>

using namespace std;

int main() {

    int n, w;
    vector<int> v;

    cin >> n >> w;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        v.push_back(x);
    }

    vector<int> dp(w + 1, 0);
    dp[0] = 1;
    for(int i = 0; i <= w; i++) {
        for(int j = 0; j < n; j++) {
            if(i - v[j] >= 0) {
                dp[i] += (dp[i - v[j]] % 1000000007);
            }
        }
    }

    cout << dp[w] % 1000000007 << endl;
    return 0;
}

/*
动态规划本身就是在数学上可以证明的性质的基础上进行的
本身就是一个递推的数学过程

通过合理的状态划分，使得每次引入一个新因素（如新物品、新阶段、新决策）后，所有可能影响当前状态值的路径/方式都是可枚举的，并且可以通过递推公式有效地更新。

*/