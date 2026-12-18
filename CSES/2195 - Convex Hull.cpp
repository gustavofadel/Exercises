#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using i128 = __int128_t;

struct Point {
    ll x, y;
    bool operator<(const Point &o) const {
        return tie(x, y) < tie(o.x, o.y);
    }
};

inline i128 cross(const Point &a, const Point &b, const Point &c) {
    return i128(b.x - a.x) * (c.y - a.y) - i128(b.y - a.y) * (c.x - a.x);
}

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Point> pts(n);
    rep(i, 0, n) cin >> pts[i].x >> pts[i].y;
    sort(all(pts));

    vector<Point> hull;
    hull.reserve(2 * n);

    rep(i, 0, n) {
        while (sz(hull) >= 2 && cross(hull[sz(hull) - 2], hull.back(), pts[i]) < 0) {
            hull.pop_back();
        }
        hull.pb(pts[i]);
    }

    int lowerSize = sz(hull);
    per(i, n - 2, 0) {
        while (sz(hull) > lowerSize && cross(hull[sz(hull) - 2], hull.back(), pts[i]) < 0) {
            hull.pop_back();
        }
        hull.pb(pts[i]);
    }

    hull.pop_back();
    cout << sz(hull) << '\n';
    for (const auto &p : hull) {
        cout << p.x << ' ' << p.y << '\n';
    }

    return 0;
}
