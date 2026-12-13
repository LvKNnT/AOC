#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;
const int INF = 1e18;

vector<vector<vector<vector<int> > > > dijkstra(vector<vector<int> >& gu,
        vector<vector<vector<vector<vector<int> > > > >& dd, vector<vector<int> >& src) {
    int n = gu.size(), np = dd[0][0].size();
    vector<vector<vector<vector<int> > > > vis(4, vector<vector<vector<int> > > (n, vector<vector<int> > (n, vector<int> (np, INF))));
    priority_queue<vector<int>, vector<vector<int> >, greater<vector<int> > > q;

    for(auto& u : src) {
        vis[u[1]][u[2]][u[3]][u[4]] = 0;
        q.push(u);
    }

    while(!q.empty()) {
        vector<int> u = q.top();
        q.pop();
        if(u[0] > vis[u[1]][u[2]][u[3]][u[4]]) continue;

        vector<vector<int> >& cur = dd[gu[u[2]][u[3]]][u[1]][u[4]];
        for(int p=0;p<np;++p) {
            if(u[2] > 0 && cur[0][p] != INF && u[0] + cur[0][p] + 1 < vis[2][u[2] - 1][u[3]][p]) {
                vis[2][u[2] - 1][u[3]][p] = u[0] + cur[0][p] + 1;
                q.push({vis[2][u[2] - 1][u[3]][p], 2, u[2] - 1, u[3], p});
            }
            if(u[2] + 1 < n && cur[2][p] != INF && u[0] + cur[2][p] + 1 < vis[0][u[2] + 1][u[3]][p]) {
                vis[0][u[2] + 1][u[3]][p] = u[0] + cur[2][p] + 1;
                q.push({vis[0][u[2] + 1][u[3]][p], 0, u[2] + 1, u[3], p});
            }
            if(u[3] > 0 && cur[3][p] != INF && u[0] + cur[3][p] + 1 < vis[1][u[2]][u[3] - 1][p]) {
                vis[1][u[2]][u[3] - 1][p] = u[0] + cur[3][p] + 1;
                q.push({vis[1][u[2]][u[3] - 1][p], 1, u[2], u[3] - 1, p});
            }
            if(u[3] + 1 < n && cur[1][p] != INF && u[0] + cur[1][p] + 1 < vis[3][u[2]][u[3] + 1][p]) {
                vis[3][u[2]][u[3] + 1][p] = u[0] + cur[1][p] + 1;
                q.push({vis[3][u[2]][u[3] + 1][p], 3, u[2], u[3] + 1, p});
            }
        }
    }

    return vis;
}

void P1() {
    const int DEPTH = 8;
    const int R = 0; // R can be 1,2,...

    string line;
    vector<char> rs;
    int rz = 0;
    vector<vector<string> > rdp;
    vector<vector<string> > g;
    while(getline(cin, line)) {
        stringstream ss(line);
        string s;
        if(!(ss >> s >> s)) continue;

        rs.push_back(s[1]);
        ++rz;

        getline(cin, s);

        vector<string> vs;
        while(getline(cin, s) && !s.empty() && s != "\r") {
            vs.push_back(s);
        }
        rdp.push_back(vs);

        vs.clear();
        while(getline(cin, s) && !s.empty() && s != "\r") {
            vs.push_back(s);
        }
        g.push_back(vs);
        getline(cin, s);
    }

    int n = rdp[0].size();
    int m = g[0].size();
    int mid = (n - 1) / 2;
    int top = 0;

    vector<vector<vector<int> > > dp;
    for(int ri = 0; ri < rz; ++ri) {
        if(rs[ri] == 'T') top = ri;

        vector<vector<int> > tdp(n, vector<int> (n, 0));
        for(int i=0;i<n;++i) {
            for(int j=0;j<n;++j) {
                for(int k = 0; k < rz; ++k) if(rs[k] == rdp[ri][i][j]) {
                    tdp[i][j] = k;
                    break;
                }
            }
        }

        dp.push_back(tdp);
    }

    vector<vector<vector<vector<vector<int> > > > > dd(rz,
        vector<vector<vector<vector<int> > > > (4, vector<vector<vector<int> > > (1, vector<vector<int> > (4, vector<int> (1, INF)))));

    for(int k=0; k < rz; ++k) {
        vector<string>& ug = g[k];

        vector<int> xs = {0, (m - 1) / 2, m - 1, (m - 1) / 2};
        vector<int> ys = {(m - 1) / 2, m - 1, (m - 1) / 2, 0};

        for(int i=0;i<4;++i) {
            queue<pair<int, int> > q;
            vector<vector<int> > vis(m, vector<int> (m, 0));

            q.push({xs[i], ys[i]});
            vis[xs[i]][ys[i]] = 1;
            while(!q.empty()) {
                pair<int, int> u = q.front();
                q.pop();

                if(u.first > 0 && ug[u.first - 1][u.second] != '#' && !vis[u.first - 1][u.second]) {
                    vis[u.first - 1][u.second] = vis[u.first][u.second] + 1;
                    q.push({u.first - 1, u.second});
                }
                if(u.first + 1 < m && ug[u.first + 1][u.second] != '#' && !vis[u.first + 1][u.second]) {
                    vis[u.first + 1][u.second] = vis[u.first][u.second] + 1;
                    q.push({u.first + 1, u.second});
                }
                if(u.second > 0 && ug[u.first][u.second - 1] != '#' && !vis[u.first][u.second - 1]) {
                    vis[u.first][u.second - 1] = vis[u.first][u.second] + 1;
                    q.push({u.first, u.second - 1});
                }
                if(u.second + 1 < m && ug[u.first][u.second + 1] != '#' && !vis[u.first][u.second + 1]) {
                    vis[u.first][u.second + 1] = vis[u.first][u.second] + 1;
                    q.push({u.first, u.second + 1});
                }
            }

            for(int j=0;j<4;++j) {
                if(vis[xs[j]][ys[j]]) dd[k][i][0][j][0] = vis[xs[j]][ys[j]] - 1;
            }
        }
    }

    vector<int> xs = {0, 0, n-1, 0};
    vector<int> ys = {0, n-1, 0, 0};
    vector<int> dx = {0, 1, 0, 1};
    vector<int> dy = {1, 0, 1, 0};

    int np = 1, used = 0;
    for(int depth = 1; depth <= DEPTH; ++depth) {
        bool grow = used < R;
        int nq = grow ? np * n : np;

        vector<int> ts(nq), ps(nq);
        for(int q = 0; q < nq; ++q) {
            if(grow) { ts[q] = q / np; ps[q] = q % np; }
            else if(R == 0) { ts[q] = mid; ps[q] = 0; }
            else { ts[q] = q / (np / n); ps[q] = q % (np / n) * n + mid; }
        }

        vector<vector<vector<vector<vector<int> > > > > new_dd(rz,
            vector<vector<vector<vector<int> > > > (4, vector<vector<vector<int> > > (nq, vector<vector<int> > (4, vector<int> (nq, INF)))));

        for(int ri = 0; ri < rz; ++ri) {
            for(int k = 0; k < 4; ++k) {
                for(int p = 0; p < nq; ++p) {
                    vector<vector<int> > src = {{0, k, xs[k] + dx[k] * ts[p], ys[k] + dy[k] * ts[p], ps[p]}};
                    vector<vector<vector<vector<int> > > > vis = dijkstra(dp[ri], dd, src);

                    for(int kk=0; kk < 4; ++kk) {
                        for(int pp = 0; pp < nq; ++pp) {
                            int ii = xs[kk] + dx[kk] * ts[pp], jj = ys[kk] + dy[kk] * ts[pp];
                            for(int kkk = 0; kkk < 4; ++kkk) {
                                for(int j = 0; j < np; ++j) {
                                    int w = dd[dp[ri][ii][jj]][kkk][j][kk][ps[pp]];
                                    if(vis[kkk][ii][jj][j] != INF && w != INF)
                                        new_dd[ri][k][p][kk][pp] = min(new_dd[ri][k][p][kk][pp], vis[kkk][ii][jj][j] + w);
                                }
                            }
                        }
                    }
                }
            }
        }

        dd = new_dd;
        np = nq;
        if(grow) ++used;
    }

    vector<vector<int> > src;
    for(int i=0;i<n;++i)
        for(int p=0;p<np;++p) src.push_back({0, 3, i, 0, p});

    vector<vector<vector<vector<int> > > > vis = dijkstra(dp[top], dd, src);

    int ans = INF;
    for(int i=0;i<n;++i) {
        for(int k=0;k<4;++k) {
            for(int p=0;p<np;++p) {
                for(int pp=0;pp<np;++pp) {
                    int w = dd[dp[top][i][n - 1]][k][p][1][pp];
                    if(vis[k][i][n - 1][p] != INF && w != INF)
                        ans = min(ans, vis[k][i][n - 1][p] + w);
                }
            }
        }
    }

    cout << ans << "\n";
}

void P2() {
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

    P1();
    // P2();

    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
}
