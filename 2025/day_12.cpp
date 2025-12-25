#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 10;

// Yes, I use LLM to complete my idea, im a lazy dev huhuhu

struct Point {
    int r, c;

    bool operator<(const Point& other) const {
        return tie(r, c) < tie(other.r, other.c);
    }
};

typedef vector<Point> Polyomino;
vector<vector<Polyomino>> shape_variants;

int W, H;
vector<vector<bool>> grid;

Polyomino normalize(Polyomino p) {
    if (p.empty()) return p;
    int min_r = p[0].r, min_c = p[0].c;
    for (auto& pt : p) {
        min_r = min(min_r, pt.r);
        min_c = min(min_c, pt.c);
    }
    for (auto& pt : p) {
        pt.r -= min_r;
        pt.c -= min_c;
    }
    sort(p.begin(), p.end());
    return p;
}

Polyomino rotate(const Polyomino& p) {
    Polyomino new_p;
    for (auto& pt : p) new_p.push_back({pt.c, -pt.r});
    return normalize(new_p);
}
Polyomino flip(const Polyomino& p) {
    Polyomino new_p;
    for (auto& pt : p) new_p.push_back({pt.r, -pt.c});
    return normalize(new_p);
}

void generate_variants(const vector<string>& raw_shape) {
    Polyomino base;
    for (int r = 0; r < raw_shape.size(); ++r) {
        for (int c = 0; c < raw_shape[r].size(); ++c) {
            if (raw_shape[r][c] == '#') base.push_back({r, c});
        }
    }

    set<Polyomino> unique_variants;
    Polyomino curr = normalize(base);

    for (int k = 0; k < 2; ++k) {
        for (int i = 0; i < 4; ++i) {
            unique_variants.insert(curr);
            curr = rotate(curr);
        }
        curr = flip(curr);
    }

    shape_variants.push_back(vector<Polyomino>(unique_variants.begin(), unique_variants.end()));
}

bool fits(int r, int c, const Polyomino& poly) {
    for (const auto& pt : poly) {
        int nr = r + pt.r;
        int nc = c + pt.c;

        if (nr < 0 || nr >= H || nc < 0 || nc >= W || grid[nr][nc]) return false;
    }
    return true;
}

void toggle(int r, int c, const Polyomino& poly, bool val) {
    for (const auto& pt : poly) {
        grid[r + pt.r][c + pt.c] = val;
    }
}

bool solve(int idx, const vector<int>& pieces) {
    if (idx == pieces.size()) return true;

    int shape_id = pieces[idx];
    const auto& variants = shape_variants[shape_id];

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            for (const auto& poly : variants) {
                if (fits(r, c, poly)) {
                    toggle(r, c, poly, true);   // Place

                    if (solve(idx + 1, pieces)) return true; // Recurse

                    toggle(r, c, poly, false);  // Backtrack
                }
            }
        }
    }
    return false;
}

int get_area(int id) {
    return shape_variants[id].empty() ? 0 : shape_variants[id][0].size();
}

void part1() {
    string line;
    vector<string> all_lines;
    while (getline(cin, line)) if (!line.empty()) all_lines.push_back(line);

    int i = 0;
    vector<string> current_shape_lines;

    // Parse Shapes
    while (i < all_lines.size()) {
        line = all_lines[i];

        if (line.find('x') != string::npos && line.find(':') != string::npos) break;

        if (line.back() == ':') {
            if (!current_shape_lines.empty()) {
                generate_variants(current_shape_lines);
                current_shape_lines.clear();
            }
            i++;
            continue;
        }
        current_shape_lines.push_back(line);
        i++;
    }

    if (!current_shape_lines.empty()) generate_variants(current_shape_lines);

    int solved_count = 0;

    for (; i < all_lines.size(); ++i) {
        line = all_lines[i];

        size_t colon = line.find(':');
        size_t x_pos = line.find('x');

        W = stoi(line.substr(0, x_pos));
        H = stoi(line.substr(x_pos + 1, colon - x_pos - 1));

        stringstream ss(line.substr(colon + 1));
        int count, id = 0;
        vector<int> pieces;
        int total_area = 0;

        while (ss >> count) {
            for (int k = 0; k < count; ++k) {
                if (id < shape_variants.size()) {
                    pieces.push_back(id);
                    total_area += get_area(id);
                }
            }
            id++;
        }

        if (total_area > W * H) continue;

        sort(pieces.begin(), pieces.end(), [](int a, int b) {
            return get_area(a) > get_area(b);
        });

        grid.assign(H, vector<bool>(W, false));
        if (solve(0, pieces)) {
            solved_count++;
        }
    }

    cout << solved_count << endl;
}

void part2() {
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
        part1();
//        part2();
//    }

    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
}
