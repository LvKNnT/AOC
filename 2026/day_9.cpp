#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;
const int INF = 1e18;

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

// Direction bits:
// Up = 1, Right = 2, Down = 4, Left = 8

const string TILE = "|-F7LJ";
const int MASK[] = {5, 10, 6, 12, 3, 9};

int cost(char c, int x, int y) {
    int base = 1LL + x + y * 1000LL;

    switch(c) {
        case '|': return base * 2;
        case '-': return base * 3;
        case 'F': return base * 5;
        case '7': return base * 7;
        case 'L': return base * 11;
        case 'J': return base * 13;
        default:  return 0;
    }
}

bool fix(vector<string>& vs, int x, int y) {
    if(vs[x][y] != '.') return false;

    int n = vs.size(), m = vs[0].size();

    int st = 0;
    if(x == 0 || vs[x-1][y] == '#' || vs[x-1][y] == '-' || vs[x-1][y] == 'L' || vs[x-1][y] == 'J') st += 8;
    if(y == 0 || vs[x][y-1] == '#' || vs[x][y-1] == '|' || vs[x][y-1] == '7' || vs[x][y-1] == 'J') st += 4;
    if(x == n-1 || vs[x+1][y] == '#' || vs[x+1][y] == '-' || vs[x+1][y] == 'F' || vs[x+1][y] == '7') st += 2;
    if(y == m-1 || vs[x][y+1] == '#' || vs[x][y+1] == '|' || vs[x][y+1] == 'F' || vs[x][y+1] == 'L') st += 1;

    switch(st) {
        case 10 : {
            vs[x][y] = '-';
            return true;
            break;
        }
        case 5 : {
            vs[x][y] = '|';
            return true;
            break;
        }
        case 12 : {
            vs[x][y] = 'F';
            return true;
            break;
        }
        case 6 : {
            vs[x][y] = 'L';
            return true;
            break;
        }
        case 3 : {
            vs[x][y] = 'J';
            return true;
            break;
        }
        case 9 : {
            vs[x][y] = '7';
            return true;
            break;
        }
        default: break;
    }

    return false;
}

bool connect(vector<string>& vs, int x, int y) {
    if(vs[x][y] != '.') return false;

    int n = vs.size(), m = vs[0].size();

    int st = 0;
    if(x > 0 && (vs[x-1][y] == '|' || vs[x-1][y] == '7' || vs[x-1][y] == 'F')) st += 8;
    if(y > 0 && (vs[x][y-1] == '-' || vs[x][y-1] == 'F' || vs[x][y-1] == 'L')) st += 4;
    if(x < n - 1 && (vs[x+1][y] == '|' || vs[x+1][y] == 'J' || vs[x+1][y] == 'L')) st += 2;
    if(y < m - 1 && (vs[x][y+1] == '-' || vs[x][y+1] == '7' || vs[x][y+1] == 'J')) st += 1;

    switch(st) {
        case 10 : {
            vs[x][y] = '|';
            return true;
            break;
        }
        case 5 : {
            vs[x][y] = '-';
            return true;
            break;
        }
        case 12 : {
            vs[x][y] = 'J';
            return true;
            break;
        }
        case 6 : {
            vs[x][y] = '7';
            return true;
            break;
        }
        case 3 : {
            vs[x][y] = 'F';
            return true;
            break;
        }
        case 9 : {
            vs[x][y] = 'L';
            return true;
            break;
        }
        default: break;
    }

    return false;
}

void P1() {
    vector<string> vs;
    string s;
    while(cin >> s) {
        vs.push_back(s);
    }
    int n = vs.size(), m = vs[0].size();

    for(int k=0;k<10;++k){
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                connect(vs,i, j);
                fix(vs,i, j);
            }
        }
    }

    int sum = 0;
    for(int i=0;i<n;++i) {
        for(int j=0;j<m;++j) {
            sum += cost(vs[i][j], i, j);
        }
    }
    cout << sum << "\n";
}

// Rollback Disjoint Set Union
struct DSU {
    vector<int> p, sz;
    vector<pair<int, int>> history;

    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        while(x != p[x])
            x = p[x];

        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if(a == b) return;

        if(sz[a] < sz[b])
            swap(a, b);

        history.push_back({a, b});

        p[b] = a;
        sz[a] += sz[b];
    }

    void rollback(int snapshot) {
        while((int)history.size() > snapshot) {
            auto [a, b] = history.back();
            history.pop_back();

            p[b] = b;
            sz[a] -= sz[b];
        }
    }
};

struct Solver {
    struct Edge {
        int u, v;
        int state = -1;
    };

    int n, m, N = 0;

    vector<string> g;
    vector<vector<int>> id;
    vector<array<int, 4>> adj;
    vector<Edge> edges;

    // Number of connected and unknown edges
    vector<int> on, unk;

    // History of assigned edges
    vector<int> trail;

    DSU dsu;

    Solver(vector<string> vs)
        : n(vs.size()),
          m(vs[0].size()),
          g(move(vs)),
          id(n, vector<int>(m, -1)),
          dsu(0) {

        // Assign an ID to each non-obstruction tile
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                if(g[i][j] != '#')
                    id[i][j] = N++;
            }
        }

        dsu = DSU(N);

        adj.assign(N, {-1, -1, -1, -1});
        on.assign(N, 0);
        unk.assign(N, 0);

        // Construct potential edges
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                if(id[i][j] == -1)
                    continue;

                int u = id[i][j];

                // Only right and down to avoid duplicates
                for(int d : {1, 2}) {
                    int x = i + dr[d];
                    int y = j + dc[d];

                    if(x >= n || y >= m)
                        continue;

                    if(id[x][y] == -1)
                        continue;

                    int v = id[x][y];
                    int k = edges.size();

                    edges.push_back({u, v, -1});

                    adj[u][d] = k;
                    adj[v][(d + 2) % 4] = k;

                    unk[u]++;
                    unk[v]++;
                }
            }
        }
    }

    // Set an edge to connected (1) or disconnected (0)
    bool assign(int k, int val, deque<int>& q) {
        auto& e = edges[k];

        if(e.state != -1)
            return e.state == val;

        int u = e.u;
        int v = e.v;

        if(val == 1) {
            // Cannot have more than two connections
            if(on[u] == 2 || on[v] == 2)
                return false;

            int a = dsu.find(u);
            int b = dsu.find(v);

            // Reject a premature closed loop
            if(a == b && dsu.sz[a] != N)
                return false;

            dsu.unite(a, b);
        }

        e.state = val;
        trail.push_back(k);

        for(int w : {u, v}) {
            unk[w]--;
            on[w] += val;
            q.push_back(w);
        }

        return true;
    }

    // Undo all changes after a snapshot
    void undo(int s, int t) {
        while((int)trail.size() > s) {
            int k = trail.back();
            trail.pop_back();

            auto& e = edges[k];

            for(int w : {e.u, e.v}) {
                unk[w]++;
                on[w] -= e.state;
            }

            e.state = -1;
        }

        dsu.rollback(t);
    }

    // Deduce as many edges as possible
    bool propagate(deque<int>& q) {
        while(true) {

            // Rules 1 and 2: local constraints
            while(!q.empty()) {
                int u = q.front();
                q.pop_front();

                // Impossible degree
                if(on[u] > 2 || on[u] + unk[u] < 2)
                    return false;

                if(on[u] != 2 && on[u] + unk[u] != 2)
                    continue;

                // Already have two edges:
                // disconnect all remaining edges.
                //
                // Only two possible edges:
                // connect all remaining edges.
                int val = (on[u] == 2 ? 0 : 1);

                for(int k : adj[u]) {
                    if(k == -1 || edges[k].state != -1)
                        continue;

                    if(!assign(k, val, q))
                        return false;
                }
            }

            // Rule 3: prevent premature cycles
            for(int k = 0; k < (int)edges.size(); ++k) {
                auto& e = edges[k];

                if(e.state != -1)
                    continue;

                int a = dsu.find(e.u);
                int b = dsu.find(e.v);

                if(a == b && dsu.sz[a] < N) {
                    if(!assign(k, 0, q))
                        return false;
                }
            }

            // No more deductions
            if(q.empty())
                return true;
        }
    }

    // Check whether it is still possible to connect
    // all vertices using connected or unknown edges
    bool connectedPossible() {
        vector<char> visited(N, false);
        vector<int> q = {0};

        visited[0] = true;

        for(int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];

            for(int k : adj[u]) {
                if(k == -1 || edges[k].state == 0)
                    continue;

                auto& e = edges[k];

                int v = e.u ^ e.v ^ u;

                if(!visited[v]) {
                    visited[v] = true;
                    q.push_back(v);
                }
            }
        }

        return (int)q.size() == N;
    }

    // Backtracking for ambiguous edges
    bool dfs() {
        int best = -1;
        pair<int, int> score = {-1, -1};

        // Prioritize the most constrained vertex
        for(int u = 0; u < N; ++u) {
            if(unk[u] == 0)
                continue;

            pair<int, int> cur = {
                2 * on[u] + 4 - unk[u],
                dsu.sz[dsu.find(u)]
            };

            if(cur > score) {
                score = cur;
                best = u;
            }
        }

        // Every edge has been determined
        if(best == -1)
            return dsu.sz[dsu.find(0)] == N;

        // Reject disconnected configurations
        if(!connectedPossible())
            return false;

        int k = -1;

        for(int a : adj[best]) {
            if(a != -1 && edges[a].state == -1) {
                k = a;
                break;
            }
        }

        // Save current state
        int s = trail.size();
        int t = dsu.history.size();

        // Try connecting, then disconnecting
        for(int val : {1, 0}) {
            deque<int> q;

            if(assign(k, val, q) &&
               propagate(q) &&
               dfs()) {
                return true;
            }

            undo(s, t);
        }

        return false;
    }

    bool solve() {
        if(N == 0)
            return false;

        deque<int> q;

        for(int u = 0; u < N; ++u)
            q.push_back(u);

        // Initialize edges from undamaged traces
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                char c = g[i][j];

                if(c == '.' || c == '#')
                    continue;

                auto p = TILE.find(c);

                if(p == string::npos)
                    return false;

                int u = id[i][j];

                for(int d = 0; d < 4; ++d) {
                    int k = adj[u][d];
                    int val = (MASK[p] >> d) & 1;

                    if(k == -1) {
                        if(val == 1)
                            return false;
                    }
                    else {
                        if(!assign(k, val, q))
                            return false;
                    }
                }
            }
        }

        if(!propagate(q))
            return false;

        if(!dfs())
            return false;

        // Convert solved edges back to characters
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                if(id[i][j] == -1)
                    continue;

                int u = id[i][j];
                int mask = 0;

                for(int d = 0; d < 4; ++d) {
                    int k = adj[u][d];

                    if(k != -1 && edges[k].state == 1)
                        mask |= (1 << d);
                }

                for(int k = 0; k < 6; ++k) {
                    if(MASK[k] == mask) {
                        g[i][j] = TILE[k];
                        break;
                    }
                }
            }
        }

        return true;
    }
};

void P2() {
    vector<string> vs;
    string s;

    while(cin >> s)
        vs.push_back(s);

    if(vs.empty())
        return;

    Solver solver(vs);

    if(!solver.solve()) {
        cout << "No valid solution\n";
        return;
    }

    int sum = 0;

    for(int i = 0; i < (int)vs.size(); ++i) {
        for(int j = 0; j < (int)vs[i].size(); ++j) {
            sum += cost(solver.g[i][j], i, j);
        }

        // Debug output
        cerr << solver.g[i] << "\n";
    }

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
    P2();

    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
}
