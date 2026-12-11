#include <bits/stdc++.h>

using namespace std;
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 998244353;
const int INF = 1e18;


void P1() {
    vector<vector<string>> grids;
    vector<string> grid;
    string s;

    while (getline(cin, s)) {
        if (!s.empty() && s.back() == '\r')
            s.pop_back();

        if (s.empty()) {
            if (!grid.empty()) {
                grids.push_back(grid);
                grid.clear();
            }
        } else {
            grid.push_back(s);
        }
    }

    // Handle the last grid if there is no trailing blank line
    if (!grid.empty())
        grids.push_back(grid);

    int ans = 1;
    for(auto& g : grids) {
        int ret = 0;
        int n = g.size(), m = g[0].size();

        queue<vector<int> > q;
        vector<vector<int> > d(n, vector<int> (m, 0));

        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(g[i][j] == '@') {
                    q.push({0, i, j});
                    d[i][j] = 1;
                }
            }
        }

        while(!q.empty()) {
            vector<int> u = q.front();
            q.pop();

            if(u[1] > 0 && g[u[1] - 1][u[2]] != '#' && !d[u[1] - 1][u[2]]) {
                d[u[1] - 1][u[2]] = d[u[1]][u[2]] + 1;
                q.push({d[u[1] - 1][u[2]], u[1] - 1, u[2]});
            }
            if(u[2] > 0 && g[u[1]][u[2] - 1] != '#' && !d[u[1]][u[2] - 1]) {
                d[u[1]][u[2] - 1] = d[u[1]][u[2]] + 1;
                q.push({d[u[1]][u[2] - 1], u[1], u[2] - 1});
            }
            if(u[1] + 1 < n && g[u[1] + 1][u[2]] != '#' && !d[u[1] + 1][u[2]]) {
                d[u[1] + 1][u[2]] = d[u[1]][u[2]] + 1;
                q.push({d[u[1] + 1][u[2]], u[1] + 1, u[2]});
            }
            if(u[2] + 1 < m && g[u[1]][u[2] + 1] != '#' && !d[u[1]][u[2] + 1]) {
                d[u[1]][u[2] + 1] = d[u[1]][u[2]] + 1;
                q.push({d[u[1]][u[2] + 1], u[1], u[2] + 1});
            }
        }

        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(g[i][j] == 'S') {
                    ret += d[i][j] - 1;
                }
            }
        }

        cout << ret << "\n";
        ans *= ret;
    }

    cout << ans << "\n";
}

using u64 = uint64_t;

struct MazeP2 {
    // nxt[position][direction]
    vector<array<int, 4>> nxt;

    // Reverse transitions
    vector<array<vector<int>, 4>> rev;

    int goal = -1;
};

struct PairP2 {
    int a, b, width;
    vector<int> d;
};

int solveP2(const vector<string>& g) {
    int n = g.size(), m = g[0].size();

    const int dx[] = {-1, 0, 1, 0};
    const int dy[] = {0, -1, 0, 1};

    vector<MazeP2> mazes;

    // STEP 1: Extract each independent maze.
    for(int x = 0; x < n; ++x) {
        for(int y = 0; y < m; ++y) {
            if(g[x][y] != '@') continue;

            MazeP2 z;

            vector<int> id(n * m, -1);
            vector<int> cells = {x * m + y};

            id[cells[0]] = 0;

            for(int p = 0; p < (int)cells.size(); ++p) {
                int r = cells[p] / m;
                int c = cells[p] % m;

                if(g[r][c] == '@' && p != 0)
                    throw runtime_error("Shared maze");

                if(g[r][c] == 'S') {
                    if(z.goal != -1)
                        throw runtime_error("Multiple targets");

                    z.goal = p;
                }

                array<int, 4> t;

                for(int d = 0; d < 4; ++d) {
                    int nr = r + dx[d];
                    int nc = c + dy[d];

                    if(nr < 0 || nr >= n ||
                       nc < 0 || nc >= m ||
                       g[nr][nc] == '#') {
                        t[d] = p;
                        continue;
                    }

                    int v = nr * m + nc;

                    if(id[v] == -1) {
                        id[v] = cells.size();
                        cells.push_back(v);
                    }

                    t[d] = id[v];
                }

                z.nxt.push_back(t);
            }

            if(z.goal == -1)
                return -1;

            // Build reverse transitions.
            z.rev.resize(z.nxt.size());

            for(int p = 0; p < (int)z.nxt.size(); ++p)
                for(int d = 0; d < 4; ++d)
                    z.rev[z.nxt[p][d]][d].push_back(p);

            mazes.push_back(move(z));
        }
    }

    int k = mazes.size();

    if(k == 0) return 0;

    // Ensure combined states fit in uint64_t.
    u64 total = 1;

    for(auto& z : mazes) {
        if(total > numeric_limits<u64>::max() / z.nxt.size())
            throw runtime_error("State encoding overflow");

        total *= z.nxt.size();
    }

    // STEP 2: Build pairwise pattern databases.
    vector<PairP2> tables;

    auto build = [&](int a, int b) {
        const auto& A = mazes[a];
        const auto& B = mazes[b];

        int w = B.nxt.size();

        PairP2 p{
            a, b, w,
            vector<int>(A.nxt.size() * w, -1)
        };

        int target = A.goal * w + B.goal;

        vector<int> q = {target};

        p.d[target] = 0;

        // Reverse BFS on the product of two mazes.
        for(size_t head = 0; head < q.size(); ++head) {
            int u = q[head];

            int x = u / w;
            int y = u % w;

            for(int dir = 0; dir < 4; ++dir) {
                for(int px : A.rev[x][dir]) {
                    for(int py : B.rev[y][dir]) {
                        int v = px * w + py;

                        if(p.d[v] != -1)
                            continue;

                        p.d[v] = p.d[u] + 1;
                        q.push_back(v);
                    }
                }
            }
        }

        tables.push_back(move(p));
    };

    if(k == 1) {
        build(0, 0);
    } else {
        for(int i = 0; i < k; ++i)
            for(int j = i + 1; j < k; ++j)
                build(i, j);
    }

    for(auto& p : tables)
        if(p.d[0] == -1)
            return -1;

    // Check the hardest pairs first for earlier pruning.
    sort(tables.begin(), tables.end(),
        [](const auto& a, const auto& b) {
            return a.d[0] > b.d[0];
        }
    );

    // STEP 3: IDA* search.
    vector<int> start(k, 0);

    // Maximum remaining depth previously explored.
    unordered_map<u64, int> seen;

    auto encode = [&](const vector<int>& pos) {
        u64 key = 0;

        for(int i = 0; i < k; ++i)
            key = key * mazes[i].nxt.size() + pos[i];

        return key;
    };

    bool cutoff;

    auto dfs = [&](auto&& self,
                   const vector<int>& pos,
                   int rem) -> bool {

        u64 key = encode(pos);

        auto it = seen.find(key);

        // Previously explored with at least as much depth.
        if(it != seen.end() && it->second >= rem)
            return false;

        int h = 0;

        // Pairwise admissible heuristic.
        for(const auto& p : tables) {
            int d = p.d[pos[p.a] * p.width + pos[p.b]];

            if(d == -1)
                return false;

            // Prune immediately.
            if(d > rem) {
                cutoff = true;
                return false;
            }

            h = max(h, d);
        }

        // All robots reached their targets.
        if(h == 0)
            return true;

        seen[key] = rem;

        vector<int> next(k);

        for(int dir = 0; dir < 4; ++dir) {
            bool changed = false;

            for(int i = 0; i < k; ++i) {
                next[i] = mazes[i].nxt[pos[i]][dir];

                changed |= (next[i] != pos[i]);
            }

            if(changed && self(self, next, rem - 1))
                return true;
        }

        return false;
    };

    // Start from the strongest initial lower bound.
    for(int bound = tables.front().d[0]; ; ++bound) {
        seen.clear();
        cutoff = false;

        if(dfs(dfs, start, bound))
            return bound;

        if(!cutoff)
            return -1;
    }
}

void P2() {
    vector<string> grid;
    string s;

    int ans = 1;
    bool possible = true;

    auto process = [&]() {
        if(grid.empty())
            return;

        int ret = solveP2(grid);

        cout << ret << "\n";

        if(ret == -1)
            possible = false;
        else
            ans *= ret;

        grid.clear();
    };

    while(getline(cin, s)) {
        if(!s.empty() && s.back() == '\r')
            s.pop_back();

        if(s.empty())
            process();
        else
            grid.push_back(s);
    }

    process();

    cout << (possible ? ans : -1) << "\n";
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
