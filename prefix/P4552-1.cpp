#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

/*
直接用差分数组: 
    1. 任意一次操作, 期望可以减少相邻两数的差, 不然是无效操作, 进一步, 希望之减少差分绝对值, 而不存在增大差分绝对值的操作
    2. 另一方面, 任何一个差分都要归零
    3. 因此只要把所有同号差分合并, 就是最优解(正值差分变了, 负值差分也变了, 所以不能把正负差分合并)
    4. 第一个数字的位置是不影响差分过程的, 但影响最后的baseline
    5. 注意到: 每一次修改一个正差分或负差分, 都会有一个对位的差分被修改, 
    但正差分和负差分以1为单位的时候总数是不一样的, 也就是说配对的情况不唯一, 配对的方式也就是最后baseline可能的取值
*/

//经验: 对于不可以直接简单刻画操作的问题, 一定要考虑一下数学上是否存在可以推导的性质和结论
// 要对结果性质是否 data-driven 有一个清晰的认识, 本题的性质并非 data-driven, 而是数学上可以证明的

#define int long long
int n , a[100001],C[100001],sum1=0,sum2=0;
signed main()
{
	cin >> n;
	for(int i = 1 ; i <= n ; i++)
	{
		cin >> a[i];
	}
	for(int i = 2 ; i <= n ; i++)
	{
		C[i] = a[i] - a[i - 1];
		if(C[i] > 0) sum1 += C[i];
		else sum2 -= C[i];
	}
	cout << max(sum1 , sum2) << "\n" << abs(sum1 - sum2) + 1 << "\n";
}