#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 7;

void part1() {
    vector<string> ss;
    vector<int> num, cal;
    vector<string> ops;
    int op_num = 0;

    string s;
    while(cin >> s) {
        try {
            num.push_back(stoll(s));
        }
        catch (const std::exception& e) {
            ops.push_back(s);
        }
    }

    op_num = ops.size();
    for(int i=0; i<ops.size();++i) {
        if(ops[i] == "+") {
            cal.push_back(0);
        }
        else cal.push_back(1);
    }
    for(int i=0,j=0; i<num.size();++i, j = (j+1)%op_num) {
        if(ops[j] == "+") {
            cal[i%op_num] += num[i];
        }
        else cal[i%op_num] *= num[i];
    }

    int res = 0;
    for(auto n : cal) {
//        cout << n << "\n";
        res += n;
    }
    cout << res << "\n";
}

int solve_block(const vector<string>& grid, int start_col, int end_col) {
    vector<int> numbers;
    char op = ' ';
    int rows = grid.size();

    for (int c = start_col; c <= end_col; ++c) {
        char ch = grid[rows - 1][c];
        if (ch == '+' || ch == '*') {
            op = ch;
        }
    }

    for (int c = start_col; c <= end_col; ++c) {
        string num_str = "";

        for (int r = 0; r < rows - 1; ++r) {
            if (isdigit(grid[r][c])) {
                num_str += grid[r][c];
            }
        }

        if (!num_str.empty()) {
            numbers.push_back(stoll(num_str));
        }
    }

    if (numbers.empty()) return 0;

    int result = (op == '*') ? 1 : 0;

    if (op == '+') {
        result = 0;
        for (int n : numbers) result += n;
    } else {
        result = 1;
        for (int n : numbers) result *= n;
    }

    return result;
}

void part2() {
    vector<string> grid;
    string line;
    size_t max_width = 0;

    while (getline(cin, line)) {
        if (!line.empty()) {
            if (line.back() == '\r') line.pop_back();
            grid.push_back(line);
            max_width = max(max_width, line.length());
        }
    }

    for (auto& s : grid) {
        s.resize(max_width, ' ');
    }

    int total_sum = 0;
    int rows = grid.size();
    int start_col = 0;

    for (int c = 0; c <= max_width; ++c) {
        bool is_separator = false;

        if (c == max_width) {
            is_separator = true;
        } else {
            bool all_spaces = true;
            for (int r = 0; r < rows; ++r) {
                if (grid[r][c] != ' ') {
                    all_spaces = false;
                    break;
                }
            }
            if (all_spaces) is_separator = true;
        }

        if (is_separator) {
            if (c > start_col) {
                total_sum += solve_block(grid, start_col, c - 1);
            }
            start_col = c + 1;
        }
    }

    cout << total_sum << "\n";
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
