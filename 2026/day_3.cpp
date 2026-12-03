#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

void P1() {
    vector<string> vs;
    string s;
    while(cin >> s) {
        vs.push_back(s);
    }

    int n = vs.size(), m = vs[0].size();
    int cnt = 0;
    for(int i=0; i<n;++i) {
        for(int j=0;j<m;++j) {
            if(vs[i][j] != '#') continue;

            int mx_k = min(n - i, m - j);
            for(int k=1;k<mx_k;++k) {
                if(vs[i][j+k] != '#') continue;
                if(vs[i+k][j+k] != '#') continue;
                if(vs[i+k][j] != '#') continue;

                ++cnt;
            }
        }
    }

    cout << cnt << "\n";
}

void P2() {
    vector<string> vs;
    string s;
    while(cin >> s) {
        vs.push_back(s);
    }

    int n = vs.size(), m = vs[0].size();
    int cnt = 0;
    for(int i=0; i<n;++i) {
        for(int j=0;j<m;++j) {
            if(vs[i][j] != '#') continue;

            int mx_k = min(n - i, m - j);
            for(int k=1;k<mx_k;++k) {
                if(vs[i][j+k]   == '#'
                && vs[i+k][j+k] == '#'
                && vs[i+k][j]   == '#') {
                    ++cnt;
                }

                int mx_l = min(n - i - k, j+1);
                for(int l=1;l<mx_l;++l) {
                    if(vs[i+l][j+k] != '#') continue;
                    if(vs[i+l+k][j+k-l] != '#') continue;
                    if(vs[i+k][j-l] != '#') continue;

                    ++cnt;
                }
            }
        }
    }

    cout << cnt << "\n";
}

signed main() {
    auto begin = std::chrono::high_resolution_clock::now();
    srand(time(0));

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    if(fopen("CS.INP","r")) {
        freopen("CS.INP","r",stdin);
        freopen("CS.OUT","w",stdout);
    }
//    int t;
//    cin >> t;
//    while(t--) {
//        bruh();
//    }

    // P1();
    // P2();

    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
}
