#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>

using namespace std;

using Q = boost::multiprecision::cpp_rational;

struct Row {
    map<int, Q> a;
    Q x = 0, y = 0;

    void add(int i, const Q& v) {
        if(v == 0) return;

        a[i] += v;

        if(a[i] == 0)
            a.erase(i);
    }
};

pair<long long, long long> coord(const string& s) {
    size_t p = s.find(',');

    return {
        stoll(s.substr(0, p)),
        stoll(s.substr(p + 1))
    };
}

void solve(const string& target) {
    unordered_map<string, int> ids;
    vector<vector<int>> adj;
    vector<Row> rows;

    auto id = [&](const string& s) {
        auto [it, inserted] = ids.emplace(s, ids.size());

        if(inserted)
            adj.emplace_back();

        return it->second;
    };

    // Target receives ID 0, so it is eliminated last.
    int t = id(target);

    string line;

    // Step 1: Construct linear equations.
    while(getline(cin, line)) {
        stringstream ss(line);
        vector<string> vs;

        for(string s; ss >> s;)
            vs.push_back(s);

        if(vs.empty()) continue;

        Row r;
        int u = id(vs[0]);

        if(vs.size() == 4 && vs[2] == "at") {
            // A is at x,y
            // A = (x,y)

            auto [x, y] = coord(vs[3]);

            r.add(u, 1);
            r.x = x;
            r.y = y;
        }
        else if(vs.size() == 5 && vs[3] == "from") {
            // A is x,y from B
            // A - B = (x,y)

            auto [x, y] = coord(vs[2]);

            r.add(u, 1);
            r.add(id(vs[4]), -1);

            r.x = x;
            r.y = y;
        }
        else if(vs.size() == 6 && vs[2] == "between") {
            // A is between B and C
            // 2A - B - C = (0,0)

            r.add(u, 2);
            r.add(id(vs[3]), -1);
            r.add(id(vs[5]), -1);
        }
        else {
            throw runtime_error("Invalid instruction: " + line);
        }

        if(r.a.empty()) {
            if(r.x != 0 || r.y != 0)
                throw runtime_error("Inconsistent instruction");

            continue;
        }

        int k = rows.size();

        for(auto& [i, c] : r.a)
            adj[i].push_back(k);

        rows.push_back(move(r));
    }

    // Step 2: Find all equations connected to the target.

    vector<bool> seenVar(ids.size(), false);
    vector<bool> seenRow(rows.size(), false);

    vector<int> component;
    queue<int> q;

    seenVar[t] = true;
    q.push(t);

    while(!q.empty()) {
        int u = q.front();
        q.pop();

        for(int k : adj[u]) {
            if(seenRow[k]) continue;

            seenRow[k] = true;
            component.push_back(k);

            for(auto& [i, c] : rows[k].a) {
                if(seenVar[i]) continue;

                seenVar[i] = true;
                q.push(i);
            }
        }
    }

    // Step 3: Sparse Gaussian elimination.

    vector<optional<Row>> basis(ids.size());

    for(int k : component) {
        Row r = move(rows[k]);

        while(!r.a.empty()) {
            // Always choose the largest variable ID.
            // Therefore, target ID 0 is eliminated last.

            int p = r.a.rbegin()->first;
            Q c = r.a.rbegin()->second;

            if(!basis[p]) {
                // Normalize the pivot coefficient to 1.

                for(auto& [i, v] : r.a)
                    v /= c;

                r.x /= c;
                r.y /= c;

                basis[p] = move(r);
                break;
            }

            // Eliminate variable p from the current row.

            const Row& b = *basis[p];

            for(auto& [i, v] : b.a)
                r.add(i, -c * v);

            r.x -= c * b.x;
            r.y -= c * b.y;
        }
    }

    // Step 4: Retrieve the target coordinates.

    if(!basis[t]) {
        cout << "Target cannot be uniquely determined\n";
        return;
    }

    cout << basis[t]->x << ","
         << basis[t]->y << "\n";
}

void P1() {
    solve("SHOVEL");
}

void P2() {
    solve("X");
}

signed main() {
    auto begin = chrono::high_resolution_clock::now();

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    if(FILE* f = fopen("CS.INP", "r")) {
        fclose(f);
        freopen("CS.INP", "r", stdin);
        freopen("CS.OUT", "w", stdout);
    }

    // P1();
    // P2();

    auto end = chrono::high_resolution_clock::now();

    cerr << "Time measured: "
         << chrono::duration<double>(end - begin).count()
         << " seconds.\n";

    return 0;
}
