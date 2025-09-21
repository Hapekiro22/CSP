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
    for(int i = 0; i < n; i++) {
    /*for(int i = 0; i <= w; i++) {
        cout << dp[i] << " ";
    }
    cout << endl;*/
        for(int j = w; j >= v[i]; j--) {
            int count = j/v[i];
            for(int k = 1; k <= count; k++) {
                if(j - k*v[i] >= 0) {
                    dp[j] += (dp[j - k*v[i]] % 1000000007);
                    dp[j] %= 1000000007;
                }
            }
        }
    }

    cout << dp[w] % 1000000007 << endl;
    return 0;
}

/*
这里因为要求求和序列组合上不重复, 所以不能用第二题那种搜索树递推的方式累加
如何保证序列不重复?
    1. 每次引入的变量是之前未曾引入过的, 这样就不会出现排序上的重复
    所以要考虑对引入变量的时期进行切分/状态划分
    而要统计所有方式, 就要考虑这个变量可以加多少次
    所以内部再次循环
    2. 要注意的是, 如果第二层循环是从0开始, 那么就会出现重复,因为会出现:
        1 + v + 2, 1 = 0 + v
        2 = 0 + 2v
    这样是重复的, 所以要倒序遍历
*/
