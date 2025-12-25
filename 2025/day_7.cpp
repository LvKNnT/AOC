#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

vector<string> io() {
    string s = "";
    vector<string> res;

    while(cin >> s) {
        res.push_back(s);
    }

    return res;
}

void part1() {
    vector<string> g = io();
    int n = g.size();
    int m = g[0].size();

    int res = 0;
    for(int i=1;i<n;++i) {
        for(int j=0;j<m;++j) {
            if(g[i][j] == '.') {
                if(g[i-1][j] == '|' || g[i-1][j] == 'S') {
                    g[i][j] = '|';
                }
            }
            if(g[i][j] == '^') {
                if(g[i-1][j] == '|') {
                    ++res;
                    g[i][j-1] = '|';
                    g[i][j+1] = '|';
                }
            }
        }
    }

    for(auto l : g) {
        cout << l << "\n";
    }
    cout << res << "\n";
}

void part2() {
    vector<string> g = io();
    int n = g.size();
    int m = g[0].size();
    vector<vector<int> > d(n, vector<int> (m, 0));

    for(int i=0;i<m;++i) {
        if(g[0][i] == 'S') d[0][i] = 1;
    }

    int res = 0;
    for(int i=1;i<n;++i) {
        for(int j=0;j<m;++j) {
            if(g[i][j] == '.' || g[i][j] == '|') {
                if(g[i-1][j] == '|' || g[i-1][j] == 'S') {
                    g[i][j] = '|';
                    d[i][j] += d[i-1][j];
                }
            }
            if(g[i][j] == '^') {
                if(g[i-1][j] == '|') {
                    g[i][j-1] = '|';
                    d[i][j-1] += d[i-1][j];
                    g[i][j+1] = '|';
                    d[i][j+1] += d[i-1][j];
                }
            }
        }
    }

//    for(auto u : d) {
//        for(auto v : u) {
//            cout << v << " ";
//        }
//        cout << "\n";
//    }
    for(auto val : d[n-1]) {
        res += val;
    }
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
