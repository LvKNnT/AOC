#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

void P1() {
    vector<string> vs;
    string cin_s;
    while(cin >> cin_s) {
        vs.push_back(cin_s);
    }

    int ans = 0;
    for(auto& s : vs) {

        int val_s = s.size();
        for(int m = 1;m<s.size();++m) {
            int chk = true;

            string cmp_s = "";
            int cmp_sz = 1;
            for(int p=0;p<m;++p) cmp_s += s[p];

            for(int i=1;i * m < s.size() && chk; ++i) {

                int cmp_chk = 0;
                for(int cmp_i = 0; cmp_i < cmp_sz; ++ cmp_i) {
                    for(int j=0;j < m && i*m + j < s.size() && chk;++j) {
                        if(cmp_s[j + cmp_i * m] == '?') {
                            ++cmp_chk;
                            continue;
                        }
                        if(s[i * m + j] == '?') {
                            ++cmp_chk;
                            continue;
                        }
                        if(s[j + cmp_i * m] != s[i * m + j]) {
                            chk = false;
                        }
                    }
                }

                if(cmp_chk != 0) {
                    ++cmp_sz;
                    for(int p=0;p<m;++p) cmp_s += s[p + i * m];
                }
            }

            if(chk) {
                val_s = m;
                break;
            }
        }

        ans += val_s;
    }

    cout << ans << "\n";
}

void P2() {
    vector<string> vs;
    string cin_s;
    while(cin >> cin_s) {
        vs.push_back(cin_s);
    }

    int ans = 0;
    string s = "";
    for(auto& ss : vs) s += ss;
    {

        int val_s = s.size();
        for(int m = 1;m<s.size();++m) {
            int chk = true;

            string cmp_s = "";
            int cmp_sz = 1;
            for(int p=0;p<m;++p) cmp_s += s[p];

            for(int i=1;i * m < s.size() && chk; ++i) {

                int cmp_chk = 0;
                for(int cmp_i = 0; cmp_i < cmp_sz; ++ cmp_i) {
                    for(int j=0;j < m && i*m + j < s.size() && chk;++j) {
                        if(cmp_s[j + cmp_i * m] == '?') {
                            ++cmp_chk;
                            continue;
                        }
                        if(s[i * m + j] == '?') {
                            ++cmp_chk;
                            continue;
                        }
                        if(s[j + cmp_i * m] != s[i * m + j]) {
                            chk = false;
                        }
                    }
                }

                if(cmp_chk != 0) {
                    ++cmp_sz;
                    for(int p=0;p<m;++p) cmp_s += s[p + i * m];
                }
            }

            if(chk) {
                val_s = m;
                break;
            }
        }

        ans += val_s;
    }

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
