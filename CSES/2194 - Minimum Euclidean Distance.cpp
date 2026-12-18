#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;

struct Point {
    ll x, y;
    bool operator<(const Point &o) const {
        return tie(x, y) < tie(o.x, o.y);
    }
};

inline ll dist2(const Point &a, const Point &b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    return dx * dx + dy * dy;
}

inline ll isqrtCeil(ll x) {
    ll r = ll(sqrt(static_cast<long double>(x)));
    while (r > 0 && (r - 1) * (r - 1) >= x) --r;
    while (r * r < x) ++r;
    return r;
}

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Point> pts(n);
    rep(i, 0, n) cin >> pts[i].x >> pts[i].y;
    sort(all(pts));

    ll best = dist2(pts[0], pts[1]);
    ll d = isqrtCeil(best);
    set<pair<ll, ll>> active;
    int left = 0;

    rep(i, 0, n) {
        while (left < i && pts[i].x - pts[left].x >= d) {
            active.erase({pts[left].y, pts[left].x});
            ++left;
        }
        auto it = active.lower_bound({pts[i].y - d, LLONG_MIN});
        while (it != active.end() && it->first <= pts[i].y + d) {
            ll cur = dist2(pts[i], {it->second, it->first});
            if (cur < best) {
                best = cur;
                d = isqrtCeil(best);
            }
            ++it;
        }
        active.insert({pts[i].y, pts[i].x});
    }

    cout << best << '\n';
    return 0;
}
