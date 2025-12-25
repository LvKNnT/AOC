#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 10;

// Two-phase simplex algorithm for solving linear programs of the form
//
//     maximize     c^T x
//     subject to   Ax <= b
//                  x >= 0
//
// INPUT: A -- an m x n matrix
//        b -- an m-dimensional vector
//        c -- an n-dimensional vector
//        x -- a vector where the optimal solution will be stored
//
// OUTPUT: value of the optimal solution (infinity if unbounded
//         above, nan if infeasible)
//
// To use this code, create an LP::LPSolver object with A, b, and c as arguments. Then, call Solve(x).
//
// In the case A is totally unimodular, the LP exists an integral solution. Check such condition with LP::is_unimodular(A)

namespace LP {

    typedef long double DOUBLE;
    typedef vector<DOUBLE> VD;
    typedef vector<VD> VVD;
    typedef vector<int> VI;

    const DOUBLE EPS = 1e-9;

    struct LPSolver {
      int m, n;
      VI B, N;
      VVD D;

      LPSolver(const VVD &A, const VD &b, const VD &c) :
        m(b.size()), n(c.size()), N(n + 1), B(m), D(m + 2, VD(n + 2)) {
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) D[i][j] = A[i][j];
        for (int i = 0; i < m; i++) { B[i] = n + i; D[i][n] = -1; D[i][n + 1] = b[i]; }
        for (int j = 0; j < n; j++) { N[j] = j; D[m][j] = -c[j]; }
        N[n] = -1; D[m + 1][n] = 1;
      }

      void Pivot(int r, int s) {
        double inv = 1.0 / D[r][s];
        for (int i = 0; i < m + 2; i++) if (i != r)
          for (int j = 0; j < n + 2; j++) if (j != s)
            D[i][j] -= D[r][j] * D[i][s] * inv;
        for (int j = 0; j < n + 2; j++) if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++) if (i != r) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
      }

      bool Simplex(int phase) {
        int x = phase == 1 ? m + 1 : m;
        while (true) {
          int s = -1;
          for (int j = 0; j <= n; j++) {
            if (phase == 2 && N[j] == -1) continue;
            if (s == -1 || D[x][j] < D[x][s] || D[x][j] == D[x][s] && N[j] < N[s]) s = j;
          }
          if (D[x][s] > -EPS) return true;
          int r = -1;
          for (int i = 0; i < m; i++) {
            if (D[i][s] < EPS) continue;
            if (r == -1 || D[i][n + 1] / D[i][s] < D[r][n + 1] / D[r][s] ||
              (D[i][n + 1] / D[i][s]) == (D[r][n + 1] / D[r][s]) && B[i] < B[r]) r = i;
          }
          if (r == -1) return false;
          Pivot(r, s);
        }
      }

      DOUBLE Solve(VD &x) {
        int r = 0;
        for (int i = 1; i < m; i++) if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (D[r][n + 1] < -EPS) {
          Pivot(r, n);
          if (!Simplex(1) || D[m + 1][n + 1] < -EPS) return -numeric_limits<DOUBLE>::infinity();
          for (int i = 0; i < m; i++) if (B[i] == -1) {
            int s = -1;
            for (int j = 0; j <= n; j++)
              if (s == -1 || D[i][j] < D[i][s] || D[i][j] == D[i][s] && N[j] < N[s]) s = j;
            Pivot(i, s);
          }
        }
        if (!Simplex(2)) return numeric_limits<DOUBLE>::infinity();
        x = VD(n);
        for (int i = 0; i < m; i++) if (B[i] < n) x[B[i]] = D[i][n + 1];
        return D[m][n + 1];
      }
    };

    bool is_unimodular(vector<vector<int>>& A){
        for(int i=0; i<A.size(); ++i){
            for(int j=i+1; j<A.size(); ++j){
                for(int k=0; k<A[0].size(); ++k){
                    for(int l=k+1; l<A[0].size(); ++l){
                        int det = A[i][k]*A[j][l] - A[i][l]*A[j][k];
                        if (det!=0 and det!=1 and det!=-1)return false;
                    }
                }
            }
        }
        return true;
    }

}

struct state {
public:
    state() = default;

    vector<bool> p;
    int p_int;
    vector<vector<int> > ops;
    vector<int> ops_int;
    vector<int> vol;
    map<pair<int, vector<int> >, int> vol_mp;

    void print() {
        cout << "p: [";
        for(auto b : p) {
            cout << (b ? '1' : '0');
        }
        cout << "]\n";

        cout << "p_int: " << p_int << "\n";

        cout << "ops: " << ops.size() << "_ ";
        for(auto& op : ops) {
            cout << "(";
            for(auto v : op) cout << v << ',';
            cout << ") ";
        }
        cout << "\n";

        cout << "ops_int: " << ops_int.size() << "_ ";
        for(auto& op : ops_int) {
            cout << op << " ";
        }
        cout << "\n";

        cout << "vol: {";
        for(auto& v : vol) {
            cout << v << ',';
        }
        cout << "}\n";
    }

    void inp_p(string& s) {
        for(auto& c : s) {
            if(c == '.') {
                p.push_back(0);
            }
            else p.push_back(1);
        }

        int k = 0;
        for(int i=0; i<p.size(); ++i) {
            if(p[i] == 1) k += (1 << i);
        }
        p_int = k;
    }
    void inp_ops(string& s) {
        string cur = "";
        vector<int> res;
        for(auto& c : s) {
            if(c == ',') {
                res.push_back(stoi(cur));
                cur = "";
                continue;
            }
            cur += c;
        }
        res.push_back(stoi(cur));
        ops.push_back(res);

        int k = 0;
        for(auto& v : res) {
            k += (1 << v);
        }
        ops_int.push_back(k);
    }
    void inp_vol(string& s) {
        string cur = "";
        for(auto& c : s) {
            if(c == ',') {
                vol.push_back(stoi(cur));
                cur = "";
                continue;
            }
            cur += c;
        }
        vol.push_back(stoi(cur));
    }

    int solve1() {
        int n = ops.size();
        int res = INT_MAX;
        for(int i = 0; i < (1 << n); ++i) {
            int cur = 0;
            for(int j=0;j<n;++j) {
                if(((i >> j) & 1)) {
                    cur ^= ops_int[j];
                }
            }

            if(cur == p_int) {
                res = min(res, (int) __builtin_popcount(i));
            }
        }

        return res;
    }

    int min_total_ops = INT_MAX;

    void solve_ilp(LP::VVD& A, LP::VD& b, LP::VD& c, LP::VD& current_bounds_lower, LP::VD& current_bounds_upper) {
        LP::VVD A_curr = A;
        LP::VD b_curr = b;

        int n = c.size();
        for(int i=0; i<n; ++i) {
            LP::VD row_lower(n, 0);
            row_lower[i] = -1;
            A_curr.push_back(row_lower);
            b_curr.push_back(-current_bounds_lower[i]);

            if(current_bounds_upper[i] != INT_MAX) {
                LP::VD row_upper(n, 0);
                row_upper[i] = 1;
                A_curr.push_back(row_upper);
                b_curr.push_back(current_bounds_upper[i]);
            }
        }

        LP::LPSolver lp(A_curr, b_curr, c);
        LP::VD x;
        double res = lp.Solve(x);

        if (res == -numeric_limits<double>::infinity() || res >= min_total_ops) return;

        int frac_idx = -1;
        for (int i = 0; i < n; ++i) {
            if (abs(x[i] - round(x[i])) > 1e-4) {
                frac_idx = i;
                break;
            }
        }

        if (frac_idx == -1) {
            int current_ops = 0;
            for(auto v : x) current_ops += round(v);
            min_total_ops = min(min_total_ops, current_ops);
            return;
        }

        double val = x[frac_idx];
        double original_upper = current_bounds_upper[frac_idx];
        current_bounds_upper[frac_idx] = floor(val);
        solve_ilp(A, b, c, current_bounds_lower, current_bounds_upper);
        current_bounds_upper[frac_idx] = original_upper;

        double original_lower = current_bounds_lower[frac_idx];
        current_bounds_lower[frac_idx] = ceil(val);
        solve_ilp(A, b, c, current_bounds_lower, current_bounds_upper);
        current_bounds_lower[frac_idx] = original_lower;
    }

    int solve2() {
        LP::VVD a(p.size() * 2, LP::VD(ops.size()));
        for(int i=0; i<ops.size(); ++i) {
            for(auto& op : ops[i]) {
                a[op][i] = 1;
                a[op + p.size()][i] = -1;
            }
        }

        LP::VD b;
        for(auto& v : vol) b.push_back(v);
        for(auto& v : vol) b.push_back(-v);

        LP::VD c(ops.size(), -1);

        LP::VD bounds_lower(ops.size(), 0);
        LP::VD bounds_upper(ops.size(), INT_MAX);

        min_total_ops = INT_MAX;

        solve_ilp(a, b, c, bounds_lower, bounds_upper);

        if (min_total_ops == INT_MAX) return 0;
        return min_total_ops;
    }
};

void io(vector<state>& states) {
    string s;
    state cur;
    while(cin >> s) {
        if(s[0] == '[') {
            s.erase(s.begin());
            s.erase(s.begin() + s.size() - 1);
            cur.inp_p(s);
        }
        else if(s[0] == '(') {
            s.erase(s.begin());
            s.erase(s.begin() + s.size() - 1);
            cur.inp_ops(s);
        }
        else if(s[0] == '{') {
            s.erase(s.begin());
            s.erase(s.begin() + s.size() - 1);
            cur.inp_vol(s);

            states.push_back(cur);
            cur = state();
        }
    }
}

void part1() {
    vector<state> states;
    io(states);

//    for(auto& s : states) {
//        s.print();
//    }

    int res = 0;
    for(auto& s : states) {
        res += s.solve1();
    }
    cout << res << "\n";
}

void part2() {
    vector<state> states;
    io(states);

    int res = 0;
    for(auto& s : states) {
        s.print();
        res += s.solve2();
        cout << "\n";
    }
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
