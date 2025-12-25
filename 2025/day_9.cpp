#include <bits/stdc++.h>

using namespace std;
//#define INF (int)1e18
mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());
#define int long long
const int MOD = 1e9 + 10;

vector<pair<int, int> > io() {
    string s;
    string cur = "";
    vector<pair<int, int> > res;
    while(cin >> s) {
        int a, b;
        for(auto c : s) {
            if(c == ',') {
                a = stoi(cur);
                cur = "";
                continue;
            }
            cur += c;
        }
        b = stoi(cur);
        cur = "";
        res.push_back({a, b});
    }

    return res;
}

void part1() {
    vector<pair<int, int> > q = io();
    int n = q.size();

    int res = 0;
    for(int i=0;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            res = max(res, (abs(q[i].first - q[j].first) + 1) * (abs(q[i].second - q[j].second) + 1));
        }
    }

    cout << res << "\n";
}

struct P {
    int x, y;
    P(int _x, int _y) : x(_x), y(_y) {}

    static int cross(P a, P b, P c) {
        return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    }

    static int dot(P a, P b, P c) {
        return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
    }
};

bool onSegment(P a, P b, P p) {
    return P::cross(p, a, b) == 0 && P::dot(p, a, b) <= 0;
}

bool inPolygon(vector<P> &poly, P a, bool strict = true) {
    int cnt = 0, n = poly.size();
    for(int i = 0; i < n; ++i) {
        P p = poly[i], q = poly[(i + 1) % n];
        if (onSegment(p, q, a)) return !strict;

        if (((p.y <= a.y && a.y < q.y) || (q.y <= a.y && a.y < p.y)) &&
            (a.x < (q.x - p.x) * (a.y - p.y) / (double)(q.y - p.y) + p.x)) {
            cnt = !cnt;
        }
    }
    return cnt;
}

bool doSegmentsIntersect(P a, P b, P c, P d) {
    // Standard segment intersection test using cross products
    auto sign = [](long long x) { return (x > 0) - (x < 0); };
    int c1 = sign(P::cross(a, b, c));
    int c2 = sign(P::cross(a, b, d));
    int c3 = sign(P::cross(c, d, a));
    int c4 = sign(P::cross(c, d, b));

    if (c1 && c2 && c3 && c4 && c1 != c2 && c3 != c4) return true;

    // Check for collinear overlaps using your onSegment
//    if (onSegment(a, b, c) && onSegment(a, b, d)) return true;

    return false;
}

bool rectOverlapPolygon(P rectMin, P rectMax, vector<P>& poly) {
    int n = poly.size();

    for (const auto& pt : poly) {
        if (pt.x > rectMin.x && pt.x < rectMax.x &&
            pt.y > rectMin.y && pt.y < rectMax.y) return true;
    }

    if (!inPolygon(poly, rectMin, false)) return true;
    if (!inPolygon(poly, {rectMax.x, rectMin.y}, false)) return true;
    if (!inPolygon(poly, rectMax, false)) return true;
    if (!inPolygon(poly, {rectMin.x, rectMax.y}, false)) return true;

    vector<P> rectEdges = {
        rectMin, {rectMax.x, rectMin.y},
        rectMax, {rectMin.x, rectMax.y}
    };

    for (int i = 0; i < 4; i++) {
        P r1 = rectEdges[i], r2 = rectEdges[(i+1)%4];
        P r3 = rectEdges[(i+2)%4], r4 = rectEdges[(i+3)%4];
        for (int j = 0; j < n; j++) {
            if (doSegmentsIntersect(r1, r2, poly[j], poly[(j+1)%n])) return true;
//            if (onSegment(r1, r2, poly[j]) && onSegment(r3, r4,poly[(j+1)%n])) return true;
        }
    }

//    cout << rectMin.x << " " << rectMin.y << "\n";
    return false;
}

void part2() {
    vector<pair<int, int> > q = io();
    int n = q.size();

    vector<P> qq;
    for(auto p : q) {
        qq.push_back({p.first, p.second});
    }

//    cout << (inPolygon(qq, {7, 1}, false) ? "True" : "False") << "\n";

    int res = 0;
    for(int i=0;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            int mnx = min(q[i].first, q[j].first);
            int mxx = max(q[i].first, q[j].first);
            int mny = min(q[i].second, q[j].second);
            int mxy = max(q[i].second, q[j].second);

            if(rectOverlapPolygon({mnx, mny}, {mxx, mxy}, qq)) continue;

            res = max(res, (abs(q[i].first - q[j].first) + 1) * (abs(q[i].second - q[j].second) + 1));
            cout << q[i].first << " " << q[i].second << ": " << q[j].first << " " << q[j].second << "_ " << res << "\n";
        }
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
