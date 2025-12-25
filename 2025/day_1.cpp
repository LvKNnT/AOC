#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
//#define int long long
const int MOD = 1e9 + 7;

void part1() {
    int c = 50;
    int cnt = 0;
    string s;
    while(cin >> s) {
        int sign;
        if(s[0] == 'L') sign = -1;
        else sign = 1;

        s.erase(s.begin());
        int val = stoi(s);
        c = (c + sign * val + 100) % 100;
//        cout << c << "\n";
        if (c == 0) ++cnt;
    }
    cout << cnt << "\n";
}

void part2() {
    int c = 50;
    int cnt = 0;
    string s;
    while(cin >> s) {
        int sign;
        if(s[0] == 'L') sign = -1;
        else sign = 1;

        s.erase(s.begin());
        int val = stoi(s);
        if(c + sign * val <= 0) cnt += (c == 0 ? 0 : 1) - (c + sign * val) / 100;
        if(c + sign * val > 99) cnt += (c + sign * val) / 100;
        c = ((c + sign * val) % 100 + 100 ) % 100;
//        cout << c << ": " << cnt << "\n";
    }
    cout << cnt << "\n";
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
