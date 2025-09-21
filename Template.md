# 二分搜索
```cpp
// 基础二分搜索模板（整数区间，闭区间写法）
int binary_search(int left, int right, function<bool(int)> check) {
    // 查找满足check(mid)的最小/最大值
    while(left < right) {
        int mid = left + (right - left) / 2;
        if(check(mid)) {
            right = mid; // 满足条件，收缩右边界，找最小解
        } else {
            left = mid + 1; // 不满足，收缩左边界
        }
    }
    return left;
}

// 用法示例：
// 假设要找最小的x，使得f(x) >= target
// int ans = binary_search(l, r, [&](int mid){ return f(mid) >= target; });

/*
常见用法说明：
1. 查找最小可行解（如最小满足条件的数）：right = mid
2. 查找最大可行解（如最大满足条件的数）：left = mid + 1，最后返回left-1
3. 浮点二分：while(r - l > eps) { ... }
4. STL自带：lower_bound/upper_bound
*/
```
* 二分搜索要保证搜索自变量对应的因变量取值是单调的或者近似单调的,否则不能搜索出最佳值


# 并查集
```cpp
// 并查集模板（路径压缩 + 按秩合并）
#include <vector>
using namespace std;

struct UnionFind {
    vector<int> fa, rank;
    UnionFind(int n) : fa(n), rank(n, 1) {
        for(int i = 0; i < n; ++i) fa[i] = i;
    }
    int find(int x) {
        if(fa[x] != x) fa[x] = find(fa[x]); // 路径压缩
        return fa[x];
    }
    void unite(int x, int y) {
        int fx = find(x), fy = find(y);
        if(fx == fy) return;
        if(rank[fx] < rank[fy]) fa[fx] = fy;
        else {
            fa[fy] = fx;
            if(rank[fx] == rank[fy]) rank[fx]++;
        }
    }
    bool same(int x, int y) {
        return find(x) == find(y);
    }
};

// 使用方法示例
/*
UnionFind uf(n); // n个元素（编号0~n-1）
uf.unite(a, b);  // 合并a和b所在集合
uf.find(x);      // 查询x的根
uf.same(a, b);   // 判断a和b是否在同一集合
*/
```

## 主要用途
1. 连通性问题
2. 图的连通分量
3. 最小生成树
4. 动态连通性
5. 等价关系维护
6. 区间和并

# ST表
```cpp
// ST表模板（稀疏表，用于RMQ区间最值查询）
#include <vector>
#include <cmath>
using namespace std;

struct SparseTable {
    vector<vector<int>> st;
    vector<int> lg;
    
    SparseTable(vector<int>& a) {
        int n = a.size();
        int k = __builtin_clz(1) - __builtin_clz(n); // log2(n)
        st.assign(k + 1, vector<int>(n));
        lg.assign(n + 1, 0);
        
        // 预处理log值
        for(int i = 2; i <= n; i++) {
            lg[i] = lg[i / 2] + 1;
        }
        
        // 初始化ST表
        for(int i = 0; i < n; i++) {
            st[0][i] = a[i];
        }
        
        // DP填表：st[j][i] = max(st[j-1][i], st[j-1][i + (1<<(j-1))])
        for(int j = 1; j <= k; j++) {
            for(int i = 0; i + (1 << j) <= n; i++) {
                st[j][i] = max(st[j-1][i], st[j-1][i + (1 << (j-1))]);
            }
        }
    }
    
    // 查询区间[l, r]的最大值（闭区间）
    int query(int l, int r) {
        int j = lg[r - l + 1];
        return max(st[j][l], st[j][r - (1 << j) + 1]);
    }
};

// 使用方法示例
/*
vector<int> a = {1, 3, 2, 7, 5, 4, 6};
SparseTable st(a);
int maxVal = st.query(1, 4); // 查询区间[1,4]的最大值
*/
```

理念: 提前存储所有长度为2^n区间的计算, 然后查询的时候快速拼接

## 主要用途
1. 区间最值查询 O(nlogn)预处理, O(1)查询
2. 区间gcd, lcm查询
3. 可重复贡献问题

## 注意:
1. 只适用于幂等操作
2. 不支持修改操作
3. 空间复杂度nlogn

# 线段树
```cpp
// 线段树模板（区间修改+区间查询，支持懒标记）
#include <vector>
using namespace std;

struct SegmentTree {
    vector<long long> tree, lazy;
    int n;
    
    SegmentTree(vector<int>& a) {
        n = a.size();
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(a, 1, 0, n - 1);
    }
    
    // 建树
    void build(vector<int>& a, int node, int l, int r) {
        if(l == r) {
            tree[node] = a[l];
            return;
        }
        int mid = (l + r) / 2;
        build(a, 2*node, l, mid);
        build(a, 2*node+1, mid+1, r);
        tree[node] = tree[2*node] + tree[2*node+1];
    }
    
    // 懒标记下推
    void push(int node, int l, int r) {
        if(lazy[node] != 0) {
            tree[node] += lazy[node] * (r - l + 1);
            if(l != r) {
                lazy[2*node] += lazy[node];
                lazy[2*node+1] += lazy[node];
            }
            lazy[node] = 0;
        }
    }
    
    // 区间修改（区间加法）
    void update(int node, int l, int r, int ql, int qr, long long val) {
        push(node, l, r);
        if(ql > r || qr < l) return;
        if(ql <= l && r <= qr) {
            lazy[node] += val;
            push(node, l, r);
            return;
        }
        int mid = (l + r) / 2;
        update(2*node, l, mid, ql, qr, val);
        update(2*node+1, mid+1, r, ql, qr, val);
        push(2*node, l, mid);
        push(2*node+1, mid+1, r);
        tree[node] = tree[2*node] + tree[2*node+1];
    }
    
    // 区间查询
    long long query(int node, int l, int r, int ql, int qr) {
        if(ql > r || qr < l) return 0;
        push(node, l, r);
        if(ql <= l && r <= qr) {
            return tree[node];
        }
        int mid = (l + r) / 2;
        return query(2*node, l, mid, ql, qr) + 
               query(2*node+1, mid+1, r, ql, qr);
    }
    
    // 外部接口
    void update(int l, int r, long long val) {
        update(1, 0, n-1, l, r, val);
    }
    
    long long query(int l, int r) {
        return query(1, 0, n-1, l, r);
    }
};

// 使用方法示例
/*
vector<int> a = {1, 3, 2, 7, 5};
SegmentTree st(a);
st.update(1, 3, 5);    // 区间[1,3]加5
long long sum = st.query(0, 4);  // 查询区间[0,4]的和
*/
```

## 主要用途
1. 区间修改 + 区间查询
区间加法 + 区间求和
区间赋值 + 区间最值
复杂度：O(log n)
2. 单点修改 + 区间查询
动态维护前缀和
区间最值查询
比ST表支持修改
3. 区间最值问题
RMQ问题（支持修改）
区间最大子段和
历史版本查询
4. 复合操作
区间取模
区间开方
区间位运算
5. 二分优化
在线段树上二分
找第k大元素
权值线段树
## 核心思想
分治思想：将区间递归分解为左右子区间
懒标记：延迟修改，避免每次都更新到叶子节点
区间合并：利用子区间信息合并父区间

# DFS
```cpp
#include <vector>
#include <iostream>
using namespace std;

// 基础DFS模板
void dfs(int node, vector<vector<int>>& graph, vector<bool>& visited) {
    visited[node] = true;
    // 处理当前节点
    cout << node << " ";
    
    // 遍历所有邻接节点
    for(int neighbor : graph[node]) {
        if(!visited[neighbor]) {
            dfs(neighbor, graph, visited);
        }
    }
}

// 回溯DFS模板（适用于求解、组合等问题）
void backtrack(int pos, vector<int>& path, vector<int>& nums, vector<vector<int>>& result) {
    // 终止条件
    if(pos == nums.size()) {
        result.push_back(path);
        return;
    }
    
    // 选择当前元素
    path.push_back(nums[pos]);
    backtrack(pos + 1, path, nums, result);
    path.pop_back(); // 回溯
    
    // 不选当前元素
    backtrack(pos + 1, path, nums, result);
}

// 使用示例
/*
vector<vector<int>> graph(n);
vector<bool> visited(n, false);
dfs(0, graph, visited); // 从节点0开始DFS
*/
```

# BFS
```cpp
#include <vector>
#include <queue>
#include <iostream>
using namespace std;

// 基础BFS模板
void bfs(int start, vector<vector<int>>& graph) {
    int n = graph.size();
    vector<bool> visited(n, false);
    queue<int> q;
    
    q.push(start);
    visited[start] = true;
    
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        
        // 处理当前节点
        cout << node << " ";
        
        // 遍历所有邻接节点
        for(int neighbor : graph[node]) {
            if(!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

// 最短路径BFS模板（无权图）
int bfs_shortest_path(int start, int target, vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> dist(n, -1);
    queue<int> q;
    
    q.push(start);
    dist[start] = 0;
    
    while(!q.empty()) {
        int node = q.front();
        q.pop();
        
        if(node == target) return dist[target];
        
        for(int neighbor : graph[node]) {
            if(dist[neighbor] == -1) { // 未访问
                dist[neighbor] = dist[node] + 1;
                q.push(neighbor);
            }
        }
    }
    return -1; // 无法到达
}

// 层序遍历BFS模板
void bfs_level_order(int start, vector<vector<int>>& graph) {
    queue<int> q;
    vector<bool> visited(graph.size(), false);
    
    q.push(start);
    visited[start] = true;
    
    while(!q.empty()) {
        int level_size = q.size();
        
        // 处理当前层的所有节点
        for(int i = 0; i < level_size; i++) {
            int node = q.front();
            q.pop();
            cout << node << " ";
            
            for(int neighbor : graph[node]) {
                if(!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl; // 换行表示层结束
    }
}

// 使用示例
/*
vector<vector<int>> graph(n);
bfs(0, graph); // 从节点0开始BFS
int dist = bfs_shortest_path(0, 5, graph); // 求0到5的最短路径
*/
```

# 离散化
## 基础离散化
```cpp
#include <vector>
#include <algorithm>
using namespace std;

// 基础离散化模板
struct Discretization {
    vector<int> vals;
    
    // 构造函数，传入需要离散化的数据
    Discretization(vector<int>& data) {
        vals = data;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end()); // 去重
    }
    
    // 获取x离散化后的位置（从0开始）
    int getId(int x) {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    
    // 根据离散化位置获取原始值
    int getValue(int id) {
        return vals[id];
    }
    
    // 获取离散化后的大小
    int size() {
        return vals.size();
    }
};

// 使用示例
/*
vector<int> data = {1000000, 5, 1000000, 3, 5};
Discretization disc(data);

// 原数据: [1000000, 5, 1000000, 3, 5]
// 离散化后的映射: 3->0, 5->1, 1000000->2

int pos = disc.getId(1000000); // 返回2
int val = disc.getValue(0);    // 返回3
int total = disc.size();       // 返回3
*/
```

## 二维坐标离散化
```cpp
// 二维坐标离散化模板
struct Coordinate2D {
    vector<int> xs, ys;
    
    void addPoint(int x, int y) {
        xs.push_back(x);
        ys.push_back(y);
    }
    
    void discretize() {
        // 对x坐标离散化
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        
        // 对y坐标离散化
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
    }
    
    int getX(int x) {
        return lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }
    
    int getY(int y) {
        return lower_bound(ys.begin(), ys.end(), y) - ys.begin();
    }
    
    pair<int, int> getPoint(int x, int y) {
        return {getX(x), getY(y)};
    }
};

// 使用示例
/*
Coordinate2D coord;
coord.addPoint(1000, 2000);
coord.addPoint(5, 10);
coord.addPoint(1000, 15);
coord.discretize();

auto p = coord.getPoint(1000, 2000); // 返回离散化后的坐标
*/
```
## 区间离散化
```cpp
// 区间离散化模板
struct IntervalDiscretization {
    vector<int> vals;
    
    void addInterval(int l, int r) {
        vals.push_back(l);
        vals.push_back(r);
        // 如果需要处理区间内部，可以添加 r+1
        if(r + 1 <= 1e9) vals.push_back(r + 1);
    }
    
    void discretize() {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
    }
    
    int getId(int x) {
        return lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    
    int getValue(int id) {
        return vals[id];
    }
    
    int size() {
        return vals.size();
    }
};

// 使用示例
/*
IntervalDiscretization disc;
disc.addInterval(1, 1000000);
disc.addInterval(500000, 1500000);
disc.discretize();

// 现在可以用离散化后的坐标建立数据结构
vector<int> cnt(disc.size(), 0);
int l1 = disc.getId(1), r1 = disc.getId(1000000);
// 区间[l1, r1]就是原区间[1, 1000000]在离散化后的范围
*/
```
