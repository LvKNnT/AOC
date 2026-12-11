#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;
const int INF = 1e18;

void P1() {
    string line;
    vector<string> vline;
    vector<vector<string> > vvs;
    while(getline(cin, line)) {
        stringstream ss(line);
        vline.push_back(line);

        string s;
        vector<string> vs;
        ss >> s >> s;
        while(ss >> s) {
            vs.push_back(s);
        }
        vvs.push_back(vs);
    }

    int val = 499;
    int n = vline.size();
    for(int i=0;i<n;++i) {
        if(vvs[i].size() == 3) {
            if(vvs[i][0] == "acc") {
                val += stoll(vvs[i][2]);
            }
            else {
                val = stoll(vvs[i][0]) - val;
            }
        }
        else {
            if(vvs[i][5] == "<" && val < stoll(vvs[i][6])) {
                if(vvs[i][0] == "acc") {
                    val += stoll(vvs[i][2]);
                }
                else {
                    val = stoll(vvs[i][0]) - val;
                }
            }
            else if(vvs[i][5] == ">" && val > stoll(vvs[i][6])) {
                if(vvs[i][0] == "acc") {
                    val += stoll(vvs[i][2]);
                }
                else {
                    val = stoll(vvs[i][0]) - val;
                }
            }
        }
    }
    cout << val << "\n";
}

void P2() {
    using ll = long long;
    using Interval = pair<ll, ll>;

    struct Op {
        bool add;
        ll a;
        char cmp;
        ll t;
    };

    vector<Op> ops;
    string line, s;

    // Parse instructions
    while (getline(cin, line)) {
        stringstream ss(line);
        vector<string> v;

        ss >> s >> s;
        while (ss >> s) v.push_back(s);

        if (v.empty()) continue;

        bool add = (v[0] == "acc");

        ops.push_back({
            add,
            stoll(add ? v[2] : v[0]),
            v.size() > 3 ? v[5][0] : '\0',
            v.size() > 3 ? stoll(v[6]) : 0
        });
    }

    vector<Interval> vals = {{2026, 2026}};
    vector<Interval> skip, take, nxt;

    for (auto it = ops.rbegin(); it != ops.rend(); ++it) {
        const auto& [add, a, cmp, t] = *it;

        if (vals.empty()) break;

        auto inverse = [&](ll l, ll r) -> Interval {
            if (add) return {l - a, r - a};
            return {a - r, a - l};
        };

        // Unconditional instruction
        if (!cmp) {
            for (auto& [l, r] : vals)
                tie(l, r) = inverse(l, r);

            if (!add)
                reverse(vals.begin(), vals.end());

            continue;
        }

        skip.clear();
        take.clear();
        nxt.clear();

        for (auto [l, r] : vals) {
            // Case 1: instruction not executed
            ll sl = l, sr = r;

            if (cmp == '<')
                sl = max(sl, t);
            else
                sr = min(sr, t);

            if (sl <= sr)
                skip.emplace_back(sl, sr);

            // Case 2: instruction executed
            auto [tl, tr] = inverse(l, r);

            if (cmp == '<')
                tr = min(tr, t - 1);
            else
                tl = max(tl, t + 1);

            if (tl <= tr)
                take.emplace_back(tl, tr);
        }

        // Reflection reverses interval order
        if (!add)
            reverse(take.begin(), take.end());

        // Append and merge overlapping/adjacent intervals
        auto append = [&](Interval p) {
            auto [l, r] = p;

            if (!nxt.empty() &&
                (__int128)l <= (__int128)nxt.back().second + 1) {
                nxt.back().second = max(nxt.back().second, r);
            }
            else {
                nxt.emplace_back(l, r);
            }
        };

        // Linear merge of two sorted interval sequences
        size_t i = 0, j = 0;

        while (i < skip.size() && j < take.size()) {
            if (skip[i] < take[j])
                append(skip[i++]);
            else
                append(take[j++]);
        }

        while (i < skip.size())
            append(skip[i++]);

        while (j < take.size())
            append(take[j++]);

        vals.swap(nxt);
    }

    // Count all distinct valid initial values
    ll ans = 0;

    for (auto [l, r] : vals)
        ans += r - l + 1;

    cout << ans << "\n";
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
