#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const int MAXY = 1000000;
const int NEG_INF = -1000000000;
const int INF = 1000000000;

struct MaxBIT {
    vi t;
    MaxBIT() : t(MAXY + 1, NEG_INF) {}
    void reset() {
        fill(all(t), NEG_INF);
    }
    void update(int i, int v) {
        for (; i <= MAXY; i += i & -i) {
            if (v > t[i]) t[i] = v;
        }
    }
    int query(int i) const {
        int res = NEG_INF;
        for (; i > 0; i -= i & -i) {
            if (t[i] > res) res = t[i];
        }
        return res;
    }
};

struct Point {
    int x, y, id;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    vector<Point> pts;
    pts.reserve(n + m);
    rep(i, 0, n) {
        int x, y;
        cin >> x >> y;
        pts.pb({x, y, -1});
    }
    rep(i, 0, m) {
        int x, y;
        cin >> x >> y;
        pts.pb({x, y, i});
    }

    vi ans(m, INF);
    MaxBIT b1, b2;
    const int M = MAXY + 1;

    sort(all(pts), [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.id < b.id;
    });
    for (const auto& p : pts) {
        if (p.id == -1) {
            b1.update(p.y, p.x + p.y);
            b2.update(M - p.y, p.x - p.y);
        } else {
            int v1 = b1.query(p.y);
            if (v1 > NEG_INF) ans[p.id] = min(ans[p.id], (p.x + p.y) - v1);
            int v2 = b2.query(M - p.y);
            if (v2 > NEG_INF) ans[p.id] = min(ans[p.id], (p.x - p.y) - v2);
        }
    }

    b1.reset();
    b2.reset();
    sort(all(pts), [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x > b.x;
        return a.id < b.id;
    });
    for (const auto& p : pts) {
        if (p.id == -1) {
            b1.update(p.y, -p.x + p.y);
            b2.update(M - p.y, -p.x - p.y);
        } else {
            int v1 = b1.query(p.y);
            if (v1 > NEG_INF) ans[p.id] = min(ans[p.id], (-p.x + p.y) - v1);
            int v2 = b2.query(M - p.y);
            if (v2 > NEG_INF) ans[p.id] = min(ans[p.id], (-p.x - p.y) - v2);
        }
    }

    rep(i, 0, m) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
