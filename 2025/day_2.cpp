#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

vector<int> pre1() {
    vector<int> res;

    for(int i=0;i<1e6;++i) {
        string p = to_string(i);
        string s = p + p;
        int ii = stoll(s);
        res.push_back(ii);
    }
    return res;
}

vector<int> pre2() {
    vector<int> res;
    unordered_set<int> vis;
    int max_length = 10;

    for(int i=0;i<1e6;++i) {
        string p = to_string(i);
        string s = p + p;
        while(s.size() <= max_length) {
            int ii = stoll(s);
            if(vis.find(ii) == vis.end()) {
                res.push_back(ii);
                vis.insert(ii);
            }

            s = s + p;
        }
    }
    sort(res.begin(), res.end());
    return res;
}

vector<pair<int, int> > io() {
    string s;
    cin >> s;

    string cur = "";
    int a, b;
    a = b = 0;
    vector<pair<int, int> > res;
    for(int i=0;i<s.size();++i) {
        if (s[i] == '-') {
            a = stoll(cur);
            cur = "";
            continue;
        }
        if(s[i] == ',') {
            b = stoll(cur);
            cur = "";
            res.push_back({a, b});
            continue;
        }
        cur += s[i];
    }

    // final pair
    b = stoll(cur);
    cur = "";
    res.push_back({a, b});
    return res;
}

void part1() {
    vector<int> spe = pre1();

    vector<pair<int, int> > range = io();
    int sum = 0;
    for(auto p : range) {
        cout << p.first << " " << p.second << "_ ";
        auto lower = lower_bound(spe.begin(), spe.end(), p.first);
        auto upper = upper_bound(spe.begin(), spe.end(), p.second);
        cout << *lower << " " << *upper << ": ";
        cout << (upper - lower) << ": ";
        if(upper - lower > 0) {
            for(auto it = lower; it != upper; ++it) {
                sum += *it;
            }
        }
        cout << sum << "\n";
    }
    cout << sum << '\n';
}

void part2() {
    vector<int> spe = pre2();

    vector<pair<int, int> > range = io();
    int sum = 0;
    for(auto p : range) {
        cout << p.first << " " << p.second << "_ ";
        auto lower = lower_bound(spe.begin(), spe.end(), p.first);
        auto upper = upper_bound(spe.begin(), spe.end(), p.second);
        cout << *lower << " " << *upper << ": ";
        cout << (upper - lower) << ": ";
        if(upper - lower > 0) {
            for(auto it = lower; it != upper; ++it) {
                sum += *it;
            }
        }
        cout << sum << "\n";
    }
    cout << sum << '\n';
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
