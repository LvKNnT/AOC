#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

string helper(string cur, string& op) {
    string legacy = cur;
    switch(op.size()) {
        case 3:
            cur += op[1];
            break;
        case 4:
            {
                if(op[1] == '*') {
                    int val = stoi(cur) * (op[2] - '0');
                    cur = to_string(val);
                }
                else {
                    int val = stoi(cur) / (op[2] - '0');
                    cur = to_string(val);
                }
            }
            break;
        case 5:
            {
                int val = stoi(cur);
                cur = "";

                if(val == 0) {
                    cur = "0";
                    break;
                }

                while(val > 0) {
                    cur = to_string(val % 8) + cur;
                    val /= 8;
                }
            }
            break;
        case 6:
            if(op[1] == 'b') {
                if(cur.size() > 1) cur.pop_back();
                else cur = "0";
            }
            else {
                for(int i=0;i<cur.size();++i) {
                    if(cur[i] == op[1]) {
                        cur[i] = op[4];
                    }
                }
            }
            break;
        default:
            cout << op << "\n";
            break;
    }

    if(cur.size() > 4) return legacy;
    return cur;
}

void P1() {
    vector<string> vs;
    string cin_s;
    while(cin >> cin_s) {
        vs.push_back(cin_s);
    }

    queue<string> q;
    for(int i=0;i<vs.size();++i) q.push("0");

    for(int i=0;i<3;++i) {
        int q_sz = q.size();

        for(int j=0;j<q_sz;++j) {
            for(auto& s : vs) {
                string cur = q.front();
                q.push(helper(cur, s));
            }
            q.pop();
        }
    }

    int ans = 0;
    unordered_set<int> st;
    while(!q.empty()) {
        string cur = q.front();
        int val = stoi(cur);
        q.pop();

        if(st.find(val) != st.end()) continue;
        st.insert(val);

        ans += stoi(cur);
    }

    cout << ans << "\n";
}

void P2() {
    vector<string> vs;
    string cin_s;
    while(cin >> cin_s) {
        vs.push_back(cin_s);
    }

    queue<string> q;
    for(int i=0;i<vs.size();++i) q.push("0");
    unordered_set<string> vis;
    vis.insert("0");

    for(int i=0;i<30;++i) {
        int q_sz = q.size();

        for(int j=0;j<q_sz;++j) {
            for(auto& s : vs) {
                string cur = q.front();
                string res = helper(cur, s);

                if(vis.find(res) != vis.end()) continue;

                vis.insert(res);
                q.push(res);
            }
            q.pop();
        }
    }

    int ans = 0;
    unordered_set<int> val_vis;
    for(auto& v : vis) val_vis.insert(stoi(v));
    for(auto& v : val_vis) ans += v;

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
