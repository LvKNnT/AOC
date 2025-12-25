#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

int sol1(string& s) {
    int mx = (s[s.size() - 1] - '0');
    int res = -1;
    for(int i = s.size()-2 ; i >= 0; --i) {
        int c = s[i] - '0';

        res = max(res, c * 10 + mx);
        mx = max(mx, c);
    }

    return res;
}

int sol2(string& s) {
    vector<vector<int> > mx(s.size(), vector<int> (13, 0));

    // s[-1]
    mx[s.size() - 1][1] = (s[s.size() - 1] - '0');

    for(int i=s.size() - 2; i>=0; --i) {
        int p10 = 1;
        for(int j = min((int) 12, (int)s.size() - i); j > 1; --j) p10 *= 10;
        for(int j = min((int) 12, (int)s.size() - i); j >= 1; --j) {
            mx[i][j] = max(mx[i+1][j], mx[i+1][j-1] + (s[i] - '0') * p10);
            p10 /= 10;
        }
    }
    cout << mx[0][12] << "\n";
    return mx[0][12];
}

void part1() {
    string bat;
    int sum = 0;

    while(cin >> bat) {
        sum += sol1(bat);
    }

    cout << sum << "\n";
}

void part2() {
    string bat;
    int sum = 0;

    while(cin >> bat) {
        sum += sol2(bat);
        cout << sol2(bat) << "\n";
    }

    cout << sum << "\n";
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
