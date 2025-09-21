#include <iostream>
#include <vector>

using namespace std;

int main() {

    int n, k;
    cin >> n >> k;

    long long sum;
    for(int i = 1; i <=n; i++) {
         sum += k % i;
    }

    cout << sum << endl;
    return 0;

}