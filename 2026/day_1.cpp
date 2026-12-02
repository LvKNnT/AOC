#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

void P1() {
    int t;
    unordered_map<int, int> mp;
    while(cin >> t) {
        ++mp[t];
    }

    vector<pair<int, int> > v;
    for(auto i = mp.begin(); i != mp.end(); ++i) {
        v.push_back(*i);
    }

    sort(v.begin(), v.end(), [&](pair<int, int> a, pair<int, int> b) {
        return a.second > b.second;
    });

    cout << v[0].first * v[1].first * v[2].first << "\n";
    for(auto& u : v) {
        cout << u.first << " " << u.second << "\n";
    }
}

void P2() {
    int t;
    unordered_map<int, int> mp;
    while(cin >> t) {
        ++mp[t];
    }

    vector<pair<int, int> > v;
    for(auto i = mp.begin(); i != mp.end(); ++i) {
        v.push_back(*i);
    }

    sort(v.begin(), v.end(), [&](pair<int, int> a, pair<int, int> b) {
        return a.second < b.second;
    });

    cout << v[0].first * v[1].first * v[2].first << "\n";
    for(auto& u : v) {
        cout << u.first << " " << u.second << "\n";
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
