#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

vector<pair<int, int> > inp() {
    string s;
    string cur = "";
    cin >> s;
    vector<pair<int ,int> > res;
    while(s != ".") {
        pair<int, int> p;
        for(auto c : s) {
            if (c == '-') {
                p.first = stoll(cur);
                cur = "";
                continue;
            }
            cur += c;
        }
        p.second = stoll(cur);
        cur = "";
        res.push_back(p);
        cin >> s;
    }

    sort(res.begin(), res.end());
    return res;
}

vector<int> inp_q() {
    string s;
    vector<int> res;
    while(cin >> s) {
        res.push_back(stoll(s));
    }

    sort(res.begin(), res.end());
    return res;
}

void part1() {
    vector<pair<int, int> > v_p = inp();
    vector<int> q = inp_q();
    int res = 0;

    for(int i=0, j=0; i<v_p.size() && j<q.size();) {
        if(q[j] < v_p[i].first) {
            ++j;
            continue;
        }
        if(v_p[i].second < q[j]) {
            ++i;
            continue;
        }
        ++res;
        ++j;
    }
    cout << res << "\n";
}

void part2() {
    vector<pair<int, int> > v_p = inp();
    int res = 0;
    for(int i=0; i+1<v_p.size(); ++i) {
//        cout << v_p[i].first << "-" << v_p[i].second << ": ";
        if(v_p[i].second >= v_p[i+1].first) {
            if(v_p[i].second > v_p[i+1].second) {
                v_p[i+1].second = v_p[i].second;
            }
            v_p[i].second = v_p[i+1].first - 1;
        }
//        cout << v_p[i].first << "-" << v_p[i].second << ": ";
        res += v_p[i].second - v_p[i].first + 1;
//        cout << res << "\n";
    }
    res += v_p[v_p.size() - 1].second - v_p[v_p.size() - 1].first + 1;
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
