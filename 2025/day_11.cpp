#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 10;

map<string, vector<string> > io() {
    string s;
    string root;
    map<string, vector<string> > res;

    while(cin >> s) {
        if(s[s.size() - 1] == ':') {
            s.erase(s.size() - 1);
            root = s;
        }
        else {
            res[root].push_back(s);
        }
    }
//    for(auto& p : res) {
//        cout << p.first << ": ";
//        for(auto& s : p.second) {
//            cout << s << " ";
//        }
//        cout << "\n";
//    }

    return res;
}

int solve1(map<string, vector<string>>& g, map<string, int>& dp, set<string>& vis, string cur) {
    if(vis.find(cur) != vis.end()) return dp[cur];

    vis.insert(cur);

    for(auto& v : g[cur]) {
        if(vis.find(v) == vis.end()) {
            solve1(g, dp, vis, v);
        }
        dp[cur] += dp[v];
    }

    return dp[cur];
}

void part1() {
    map<string, vector<string> > g = io();
    map<string, int> dp;
    set<string> vis;

    dp["out"] = 1;
    vis.insert("out");

    int res = solve1(g, dp, vis, "you");
    cout << res << "\n";
}

int helper2(map<string, vector<string> >& g, string from, string to) {
    map<string, int> dp;
    set<string> vis;

    dp[to] = 1;
    vis.insert(to);

    return solve1(g, dp, vis, from);
}

void part2() {
    map<string, vector<string> > g = io();

    int res = 0;

    int s_d = helper2(g, "svr", "dac");
    int d_f = helper2(g, "dac", "fft");
    int f_o = helper2(g, "fft", "out");
    res += s_d * d_f * f_o;

    int s_f = helper2(g, "svr", "fft");
    int f_d = helper2(g, "fft", "dac");
    int d_o = helper2(g, "dac", "out");
    res += s_f * f_d * d_o;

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
