#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 10;

double dis(vector<int>& a, vector<int>& b) {
    return sqrt((a[0] - b[0]) * (a[0] - b[0])
              + (a[1] - b[1]) * (a[1] - b[1])
              + (a[2] - b[2]) * (a[2] - b[2]));
}

vector<vector<int> > io() {
    string s;
    vector<vector<int> > res;
    string cur = "";

    while(cin >> s) {
        vector<int> res_cur;
        for(auto c : s) {
            if(c == ',') {
                res_cur.push_back(stoi(cur));
                cur = "";
                continue;
            }
            cur += c;
        }
        res_cur.push_back(stoi(cur));
        cur = "";
        res.push_back(res_cur);
    }

    return res;
}

class DSU {
public:
    vector<int> parent;
    vector<int> sz;

    DSU(int n) {
        parent.assign(n, 0);
        sz.assign(n, 0);
    }

    void make_set(int v) {
        parent[v] = v;
        sz[v] = 1;
    }

    int find_set(int v) {
        if (v == parent[v])
            return v;
        return parent[v] = find_set(parent[v]);
    }

    bool union_sets(int a, int b) {
        a = find_set(a);
        b = find_set(b);
        if (a != b) {
            if (sz[a] < sz[b])
                swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];

            if(sz[a] == parent.size()) return true;
        }
        return false;
    }
};

int solve1(int n, vector<pair<int ,int> >& p_q, int k) {
    DSU dsu(n);
    for(int i=0; i<n; ++i) dsu.make_set(i);

    for(int i=0;i<k;++i) {
        dsu.union_sets(p_q[i].first, p_q[i].second);
    }

    vector<int> res;
    vector<bool> vis(n, false);
    for(int i=0;i<n;++i) {
        int par = dsu.find_set(i);
        if(!vis[par]) {
            res.push_back(dsu.sz[par]);
            vis[par] = true;
        }
    }

    sort(res.begin(), res.end());
    return res[res.size() - 1] * res[res.size() - 2] * res[res.size() - 3];
}

void part1() {
    vector<vector<int> > cords = io();
    vector<pair<int, int> > p_q;
    int n = cords.size();

    for(int i = 0; i<n; ++i) {
        for(int j = i+1; j<n; ++j) {
            p_q.push_back({i, j});
        }
    }
    sort(p_q.begin(), p_q.end(), [&](pair<int, int>& a, pair<int, int>& b) {
        return dis(cords[a.first], cords[a.second]) < dis(cords[b.first], cords[b.second]);
    });

//    for(auto& p : p_q) {
//        for(auto& c : cords[p.first]) cout << c << " ";
//        cout << "+ ";
//        for(auto& c : cords[p.second]) cout << c << " ";
//        cout << "\n";
//    }

//    cout << solve1(n, p_q, 10);
    cout << solve1(n, p_q, 1000);
}

int solve2(int n, vector<pair<int ,int> >& p_q) {
    DSU dsu(n);
    for(int i=0; i<n; ++i) dsu.make_set(i);

    int i = 0;
    while(i < p_q.size()) {
        if(dsu.union_sets(p_q[i].first, p_q[i].second)) {
            return i;
        }
        ++i;
    }
}

void part2() {
    vector<vector<int> > cords = io();
    vector<pair<int, int> > p_q;
    int n = cords.size();

    for(int i = 0; i<n; ++i) {
        for(int j = i+1; j<n; ++j) {
            p_q.push_back({i, j});
        }
    }
    sort(p_q.begin(), p_q.end(), [&](pair<int, int>& a, pair<int, int>& b) {
        return dis(cords[a.first], cords[a.second]) < dis(cords[b.first], cords[b.second]);
    });

//    for(auto& p : p_q) {
//        for(auto& c : cords[p.first]) cout << c << " ";
//        cout << "+ ";
//        for(auto& c : cords[p.second]) cout << c << " ";
//        cout << "\n";
//    }

    int cal =  solve2(n, p_q);
    int res = cords[p_q[cal].first][0] * cords[p_q[cal].second][0];
    cout << res << "\n";
}

signed main() {
    auto begin = std::chrono::high_resolution_clock::now();
    srand(time(0));

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    if(fopen("testcase.INP","r")) {
        freopen("testcase.INP","r",stdin);
        freopen("testcase.OUT","w",stdout);
    }
//    int t;
//    cin >> t;
//    while(t--) {
//        part1();
        part2();
//    }

    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
}
