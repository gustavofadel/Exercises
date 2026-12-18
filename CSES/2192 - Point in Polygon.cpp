#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using i128 = __int128_t;

struct Point {
    ll x, y;
};

inline i128 cross(const Point &a, const Point &b, const Point &c) {
    return i128(b.x - a.x) * (c.y - a.y) - i128(b.y - a.y) * (c.x - a.x);
}

inline bool onSegment(const Point &a, const Point &b, const Point &p) {
    if (cross(a, b, p) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Point> poly(n);
    rep(i, 0, n) cin >> poly[i].x >> poly[i].y;

    rep(q, 0, m) {
        Point p;
        cin >> p.x >> p.y;
        bool boundary = false;
        int crossings = 0;

        rep(i, 0, n) {
            Point a = poly[i];
            Point b = poly[(i + 1) % n];
            if (onSegment(a, b, p)) {
                boundary = true;
                break;
            }
            if ((a.y > p.y) != (b.y > p.y)) {
                if (a.y > b.y) swap(a, b);
                if (cross(a, b, p) > 0) ++crossings;
            }
        }

        if (boundary) cout << "BOUNDARY\n";
        else if (crossings & 1) cout << "INSIDE\n";
        else cout << "OUTSIDE\n";
    }

    return 0;
}
