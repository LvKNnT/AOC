#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

vector<vector<char> > inp() {
    string s;
    vector<vector<char> > res;

    while(cin >> s) {
        vector<char> l_s;

        for(auto c : s) {
            l_s.push_back(c);
        }

        res.push_back(l_s);
    }

    return res;
}

bool cal1(vector<vector<char> >& g, int x, int y) {
    if(g[x][y] != '@') return false;

    int res = 0;
    int n = g.size();
    int m = g[0].size();

    if(x > 0   && y   > 0 && g[x-1][y-1] == '@') ++res;
    if(x > 0   &&            g[x-1][y]   == '@') ++res;
    if(x > 0   && y+1 < m && g[x-1][y+1] == '@') ++res;
    if(           y+1 < m && g[x][y+1]   == '@') ++res;
    if(x+1 < n && y+1 < m && g[x+1][y+1] == '@') ++res;
    if(x+1 < n &&            g[x+1][y]   == '@') ++res;
    if(x+1 < n && y   > 0 && g[x+1][y-1] == '@') ++res;
    if(           y   > 0 && g[x][y-1]   == '@') ++res;

    return res < 4;
}

void part1() {
    vector<vector<char> > g = inp();
    vector<vector<char> > gg = g;
    int n = g.size();
    int m = g[0].size();

    for(int k = 0; k*2 < min(n, m); ++k) {
        for(int j = k; j < m-k; ++j) {
            if(cal1(g, k, j)) {
                gg[k][j] = 'X';
            }
        }
        for(int j = k; j < m-k; ++j) {
            if(cal1(g, n-1-k, j)) {
                gg[n-1-k][j] = 'X';
            }
        }

        for(int i = k; i < n-k; ++i) {
            if(cal1(g, i, k)) {
                gg[i][k] = 'X';
            }
        }
        for(int i = k; i < n-k; ++i) {
            if(cal1(g, i, m-1-k)) {
                gg[i][m-1-k] = 'X';
            }
        }
    }

    int res = 0;
    for(auto v : gg) {
        for(auto c : v) {
            if(c == 'X') ++ res;
            cout << c << " ";
        }
        cout << "\n";
    }
    cout << res << "\n";
}

void part2() {
    vector<vector<char> > g = inp();
    int n = g.size();
    int m = g[0].size();

    for(int kk = 0; kk < 2000; ++kk) { // dont know why but still work bleh
        for(int k = 0; k*2 < min(n, m); ++k) {
            for(int j = k; j < m-k; ++j) {
                if(cal1(g, k, j)) {
                    g[k][j] = 'X';
                }
            }
            for(int j = k; j < m-k; ++j) {
                if(cal1(g, n-1-k, j)) {
                    g[n-1-k][j] = 'X';
                }
            }

            for(int i = k; i < n-k; ++i) {
                if(cal1(g, i, k)) {
                    g[i][k] = 'X';
                }
            }
            for(int i = k; i < n-k; ++i) {
                if(cal1(g, i, m-1-k)) {
                    g[i][m-1-k] = 'X';
                }
            }
        }
    }

    int res = 0;
    for(auto v : g) {
        for(auto c : v) {
            if(c == 'X') ++ res;
            cout << c << " ";
        }
        cout << "\n";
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
