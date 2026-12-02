#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

void P1() {
    string s;
    cin >> s;

    unordered_map<char, int> um;
    um['r'] = 0;
    um['o'] = 1;
    um['y'] = 2;
    um['g'] = 3;
    um['b'] = 4;
    um['v'] = 5;

    int cur = 0;
    int sum = 0;
    for(auto& u : s) {
        sum += (um[u] - cur % 6 < 1 ? um[u] - cur + 6 : um[u] - cur);
        cur = um[u];
    }

    cout << sum << "\n";
}

void P2() {
    string s;
    cin >> s;

    unordered_map<char, int> um;
    um['r'] = 6;
    um['o'] = 1;
    um['y'] = 2;
    um['g'] = 3;
    um['b'] = 4;
    um['v'] = 5;
    sort(s.begin(), s.end(), [&](char& a, char& b){
        return um[a] > um[b];
     });

    um['r'] = 0;

    int cur = 0;
    int sum = 0;
    for(auto& u : s) {
        sum += (um[u] - cur % 6 < 1 ? um[u] - cur + 6 : um[u] - cur);
        cur = um[u];
    }

    cout << s << "\n";
    cout << sum << "\n";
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
