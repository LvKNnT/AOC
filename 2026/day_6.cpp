#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;

void P1() {
    string s;
    const int maxN = 2026 + 1;
    vector<vector<int> > g(maxN);
    int N = 0;
    while(cin >> s) {
        // su
        int si = 0;
        string su = "";
        for(;s[si] != '-';++si) su += s[si];
        int u = stoi(su);
        N = max(N, u);

        ++si;
        string sv = "";
        for(;si < s.size(); ++si) {
            if(s[si] == ',') {
                g[u].push_back(stoi(sv));
                g[stoi(sv)].push_back(u);
                N = max(N, stoll(sv));
                sv = "";
                continue;
            }

            sv += s[si];
        }
        g[u].push_back(stoi(sv));
        g[stoi(sv)].push_back(u);
        N = max(N, stoll(sv));
    }

    queue<int> q;
    vector<bool> vis(maxN, false);
    for(int i = 1; i <= maxN; ++i) if(g[i].size() == 2) {
        q.push(i);
        vis[i] = true;
    }

    int ans = -1;
    while(!q.empty()) {
        int u = q.front();
        q.pop();

        ans = u;
        for(auto& v : g[u]) {
            if(!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
    }

    cout << ans << "\n";
}

void P2() {
    string s;
    const int maxN = 2026 + 1;
    vector<vector<int> > g(maxN);
    int N = 0;
    while(cin >> s) {
        // su
        int si = 0;
        string su = "";
        for(;s[si] != '-';++si) su += s[si];
        int u = stoi(su);
        N = max(N, u);

        ++si;
        string sv = "";
        for(;si < s.size(); ++si) {
            if(s[si] == ',') {
                g[u].push_back(stoi(sv));
                g[stoi(sv)].push_back(u);
                N = max(N, stoll(sv));
                sv = "";
                continue;
            }

            sv += s[si];
        }
        g[u].push_back(stoi(sv));
        g[stoi(sv)].push_back(u);
        N = max(N, stoll(sv));
    }

    /*
    4 corners :
        33 : anchors
        640 :
        801 :
        1252 :
    */
    queue<int> q;
    vector<int> vis1(maxN, 0);
    vector<int> vis2(maxN, 0);

    q.push(33);
    vis1[33] = 1;
    while(!q.empty()) {
        int u = q.front();
        q.pop();

        for(auto& v : g[u]) {
            if(!vis1[v]) {
                vis1[v] = vis1[u] + 1;
                q.push(v);
            }
        }
    }

    q.push(1252);
    vis2[1252] = 1;
    while(!q.empty()) {
        int u = q.front();
        q.pop();

        for(auto& v : g[u]) {
            if(!vis2[v]) {
                vis2[v] = vis2[u] + 1;
                q.push(v);
            }
        }
    }

    vector<int> vis3(maxN, 0);
    vector<pair<int, int> > pos(maxN);

    q.push(1252);
    vis3[1252] = 1;
    pos[1252] = {60, 26};
    while(!q.empty()) {
        int u = q.front();
        q.pop();

        for(auto& v : g[u]) {
            if(!vis3[v]) {
                vis3[v] = 1;
                q.push(v);

                if(vis1[v] > vis1[u] && vis2[v] > vis2[u]) pos[v] = {pos[u].first, pos[u].second + 1};
                if(vis1[v] > vis1[u] && vis2[v] < vis2[u]) pos[v] = {pos[u].first + 1, pos[u].second};
                if(vis1[v] < vis1[u] && vis2[v] > vis2[u]) pos[v] = {pos[u].first - 1, pos[u].second};
                if(vis1[v] < vis1[u] && vis2[v] < vis2[u]) pos[v] = {pos[u].first, pos[u].second - 1};
            }
        }
    }

    cout << pos[2026].first << " " << pos[2026].second << "\n";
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
