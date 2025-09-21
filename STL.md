好的 👍 我帮你整理一份 **C++ STL 常用容器 & 算法速查表**，适合开卷比赛时快速查阅。
我会以简明表格 & 示例代码的形式写，重点放在 **容器初始化 / 常用操作 / 常用算法** 上。

---

# STL 速查表（算法竞赛版）

## 一、常用容器

### 1. `vector`

```cpp
vector<int> v;                // 空
vector<int> v(n, val);        // n个val
v.push_back(x); v.pop_back();
v.size(); v.empty();
v[i]; v.at(i);
v.begin(), v.end();           // 迭代器
sort(v.begin(), v.end());     // 排序
reverse(v.begin(), v.end());  // 反转
```

---

### 2. `string`

```cpp
string s = "abc";
s.size(), s.empty();
s += "xyz"; s.push_back('a');
s.substr(pos, len);          // 子串
s.find("abc");               // 找子串
reverse(s.begin(), s.end());
```

---

### 3. `set / multiset`

```cpp
set<int> s; multiset<int> ms;
s.insert(x); s.erase(x);
s.count(x);                 // 存在返回1/0
s.find(x);                  // 找迭代器
s.lower_bound(x);           // >=x
s.upper_bound(x);           // >x
```

---

### 4. `map / multimap`

```cpp
map<int,int> mp;
mp[key] = val;
mp.find(key); mp.count(key);
mp.erase(key);
for (auto [k,v]: mp) { }
```

---

### 5. `unordered_set / unordered_map`

```cpp
unordered_set<int> us;
unordered_map<int,int> um;
us.insert(x); us.find(x);
um[key] = val;
```

（哈希表，平均 O(1)）

---

### 6. `queue / stack / deque`

```cpp
queue<int> q;   q.push(x); q.front(); q.pop();
stack<int> st;  st.push(x); st.top(); st.pop();
deque<int> dq;  dq.push_back(x); dq.push_front(x);
```

---

### 7. `priority_queue`

```cpp
priority_queue<int> pq;             // 大顶堆
priority_queue<int, vector<int>, greater<int>> pqmin; // 小顶堆
pq.push(x); pq.top(); pq.pop();
```

---

### 8. `pair / tuple`

```cpp
pair<int,int> p = {1,2};
p.first; p.second;
tie(a,b) = p;                      // 解包
tuple<int,int,int> t = {1,2,3};
auto [x,y,z] = t;
```

---

## 二、常用算法（`<algorithm>`）

### 排序与顺序操作

```cpp
sort(a.begin(), a.end());    
reverse(a.begin(), a.end());
unique(a.begin(), a.end());   // 去重，需配合erase
next_permutation(a.begin(), a.end()); 
```

### 查找

```cpp
find(a.begin(), a.end(), x);
binary_search(a.begin(), a.end(), x);
lower_bound(a.begin(), a.end(), x);
upper_bound(a.begin(), a.end(), x);
```

### 统计

```cpp
count(a.begin(), a.end(), x);
max_element(a.begin(), a.end());
min_element(a.begin(), a.end());
accumulate(a.begin(), a.end(), 0);  // 需 <numeric>
```

### 其他

```cpp
gcd(a,b); lcm(a,b);                  // 需 <numeric>
fill(a.begin(), a.end(), val);
iota(a.begin(), a.end(), start);     // 赋值为start, start+1,...
```

---

## 三、常见技巧

### vector 去重

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
```

### 二分模板

```cpp
int l=0, r=n-1, ans=-1;
while(l<=r){
    int mid=(l+r)/2;
    if(check(mid)){ ans=mid; r=mid-1; } // 找最左
    else l=mid+1;
}
```

### 快速输入输出

```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```

---


---

# `std::map` 详解（竞赛常用）

## 一、基本语法

```cpp
#include <map>
map<Key, Value> mp;
```

* **红黑树实现**，有序（自动按 `Key` 排序），查找/插入/删除 O(log n)。
* `Key` 必须可比较（默认 `<`）。

---

## 二、常用操作

### 1. 插入 & 访问

```cpp
mp[key] = val;       // 如果 key 不存在，创建并赋值
mp.insert({k, v});   // 插入，不会覆盖已有
mp.emplace(k, v);    // 原地构造，更快
```

### 2. 查找

```cpp
auto it = mp.find(key);
if (it != mp.end()) cout << it->second;
```

### 3. 删除

```cpp
mp.erase(key);       // 按key删除
mp.erase(it);        // 按迭代器删除
```

### 4. 遍历

```cpp
for (auto [k,v] : mp) {
    cout << k << " -> " << v << "\n";
}
```

### 5. 统计 & 判断

```cpp
mp.count(key);   // 存在=1，不存在=0
mp.size(); mp.empty();
```

### 6. 有序性质

```cpp
mp.lower_bound(x);   // 第一个 >=x 的迭代器
mp.upper_bound(x);   // 第一个 >x 的迭代器
mp.begin();          // 最小key
mp.rbegin();         // 最大key
```

---

## 三、在 **离散化** 中的用法

离散化就是把稀疏/大范围的数压缩到 **连续小整数编号**。

### 方法1：用 `map` 直接存下标

```cpp
vector<int> arr = {100, 5000, 100, 42};
map<int,int> mp;
for (int x : arr) mp[x] = 0;   // 先放入所有key

int idx = 0;
for (auto &kv : mp) kv.second = idx++; // 按顺序赋编号

for (int x : arr) {
    cout << "原值 " << x << " -> 离散化 " << mp[x] << "\n";
}
```

结果：

```
原值100 -> 1
原值5000 -> 2
原值100 -> 1
原值42 -> 0
```

---

### 方法2：先排序再用 map 压缩

```cpp
vector<int> arr = {100, 5000, 100, 42};
vector<int> vals = arr;
sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());

map<int,int> mp;
for (int i=0;i<(int)vals.size();i++) mp[vals[i]]=i;
```

这样 `mp[x]` 就是离散化后的编号。

---

### 方法3：不用 map，用 `lower_bound`（更快）

```cpp
vector<int> arr = {100, 5000, 100, 42};
vector<int> vals = arr;
sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());

for (int x : arr) {
    int id = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    cout << x << " -> " << id << "\n";
}
```

适合离散化后要大量查询的场景（避免 log n 的 map 查询）。

---

## 四、技巧总结

* **map vs unordered\_map**

  * `map` 有序（支持范围查询、离散化），O(log n)。
  * `unordered_map` 无序（哈希表），O(1)均摊。
* **离散化用法**

  * `map` 适合边插入边查询（动态离散化）。
  * `lower_bound` 方法适合静态离散化（所有数据已知）。
* **大数据量时**：
  如果 key 范围已知且可开数组，用数组代替 map（更快）。

---

好嘞 ✅ 我来给你写一份 **`unordered_map` 详尽用法速查表**，包括它和 `map` 的区别、常用函数、竞赛常见技巧（比如哈希+离散化、统计频率、pair哈希）。

---

# `std::unordered_map` 详解（竞赛常用）

## 一、基本语法

```cpp
#include <unordered_map>
unordered_map<Key, Value> um;
```

* **哈希表实现**，平均 O(1) 查找/插入/删除。
* **无序**，不能用 `<` 排序，但迭代遍历会有某种哈希顺序。
* 适合大数据量、频繁查找的场景。

---

## 二、常用操作

### 1. 插入 & 访问

```cpp
um[key] = val;         // 如果 key 不存在，会创建并赋默认值
um.insert({k, v});     // 插入，如果 key 已存在则不覆盖
um.emplace(k, v);      // 原地构造，性能更好
```

### 2. 查找

```cpp
auto it = um.find(key);
if (it != um.end()) cout << it->second;
```

### 3. 删除

```cpp
um.erase(key);   // 删除key
um.erase(it);    // 删除迭代器
```

### 4. 遍历

```cpp
for (auto [k,v] : um) {
    cout << k << " -> " << v << "\n";
}
```

### 5. 统计 & 判断

```cpp
um.count(key);    // 存在=1，不存在=0
um.size(); um.empty();
```

---

## 三、常见应用

### 1. 统计频率（哈希表计数）

```cpp
vector<int> arr = {1,2,2,3,1,2};
unordered_map<int,int> cnt;
for (int x : arr) cnt[x]++;   // 统计次数
```

### 2. 动态离散化（比 `map` 更快）

```cpp
unordered_map<int,int> mp;
int idx = 0;
for (int x : arr) if (!mp.count(x)) mp[x] = idx++;
```

* `map` 是有序离散化，`unordered_map` 是无序离散化。
* 如果只需要编号（不要求有序），`unordered_map` 更快。

### 3. 模拟哈希集合

```cpp
unordered_map<int,bool> vis;
vis[x] = true;   // 标记访问
if (vis.count(x)) cout << "存在";
```

### 4. 存储 pair / tuple 作为 key

默认 `unordered_map` 不支持复合类型，需要自定义哈希函数：

```cpp
struct PairHash {
    size_t operator()(const pair<int,int>& p) const {
        return hash<long long>()(((long long)p.first << 32) ^ p.second);
    }
};
unordered_map<pair<int,int>, int, PairHash> mp;
```

---

## 四、常用技巧 & 注意事项

1. **哈希冲突**

   * 理论上均摊 O(1)，但极端情况下可能退化到 O(n)。
   * 比赛中一般够快，但若数据被卡（如 hack 测试），可以考虑换 `map` 或自定义哈希。

2. **与 `map` 的区别**

   * `map`：有序（红黑树），O(log n)，支持 `lower_bound/upper_bound`。
   * `unordered_map`：无序（哈希），均摊 O(1)，不支持范围查询。

3. **大数据时优化**

   ```cpp
   unordered_map<int,int> um;
   um.reserve(1<<20);     // 预留空间，避免rehash
   um.max_load_factor(0.7); // 降低负载因子，减少冲突
   ```

4. **Key 类型要求**

   * 支持哈希的类型（内置整数/浮点/string）。
   * 自定义结构体需要写 `hash<T>`。

---

## 五、典型模板

### 1. 频率统计

```cpp
unordered_map<int,int> cnt;
for (int x : arr) cnt[x]++;
```

### 2. 离散化（无序）

```cpp
unordered_map<int,int> mp;
int id = 0;
for (int x : arr) if (!mp.count(x)) mp[x] = id++;
```

### 3. pair 哈希

```cpp
struct PairHash {
    size_t operator()(const pair<int,int>& p) const {
        return ((size_t)p.first << 32) ^ p.second;
    }
};
unordered_map<pair<int,int>, int, PairHash> mp;
```

---

⚡总结：

* **查找/统计/动态离散化 → unordered\_map**（更快）。
* **需要有序/范围查询 → map**。

---


