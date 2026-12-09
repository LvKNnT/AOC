#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;
const int INF = 1e18;

void P1() {
    string s;
    int start, length;

    string line;
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> s;
    }
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> temp >> start;
    }
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> temp >> length;
    }

    int idx = 1;
    while(s.size() < start + length) {
        for(int i = idx + idx - 2;i >= idx - 1; --i) {
            s = s + s[i];
        }
        ++idx;
    }

    for(int i=start - 1; i < start + length - 1;++i) {
        cout << s[i];
    }
}

int find_kl(int s, int n) {
    if(s < n) return 0;

    int l = 1, r = 1e7;
    int ret = 0;
    while(l <= r) {
        int m = (l + r) / 2;

        if(n + m * (m - 1) / 2 <= s) {
            ret = m;
            l = m + 1;
        }
        else r = m -1;
    }

    return ret;
}

int find_c(int p, int n) {
    if(p < n) return p;

    int l = 1, r = 1e9;
    int ret = 0;
    int k = INF;
    while(l <= r) {
        int m = (l + r) / 2;

        if(n + m * (m - 1) / 2 <= p) {
            k = m;
            l = m + 1;
        }
        else r = m - 1;
    }

    int dif_k = p - (n + k * (k - 1) / 2);
    int new_p = k - 1 + (k - dif_k - 1);

    return find_c(new_p, n);
}

void P2() {
    string s;
    int start, length;

    string line;
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> s;
    }
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> temp >> start;
    }
    {
        getline(cin, line);
        stringstream ss(line);
        string temp;
        ss >> temp >> temp >> length;
    }

    start = start + 100000000000000;

    for(int i=start - 1; i < start - 1 + length; ++i) {
        cout << s[find_c(i, s.size())];
    }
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
