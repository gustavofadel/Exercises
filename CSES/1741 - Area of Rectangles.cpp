#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

struct Event {
    int x, y1, y2, delta;
    bool operator<(const Event &o) const {
        return x < o.x;
    }
};

struct SegTree {
    int n;
    vi ys, cnt;
    vector<ll> covered;

    SegTree(const vi &ys) : n(sz(ys) - 1), ys(ys), cnt(4 * max(1, n), 0), covered(4 * max(1, n), 0) {}

    void update(int node, int l, int r, int ql, int qr, int delta) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            cnt[node] += delta;
        } else {
            int mid = (l + r) >> 1;
            update(node << 1, l, mid, ql, qr, delta);
            update(node << 1 | 1, mid + 1, r, ql, qr, delta);
        }
        if (cnt[node] > 0) covered[node] = ys[r + 1] - ys[l];
        else if (l == r) covered[node] = 0;
        else covered[node] = covered[node << 1] + covered[node << 1 | 1];
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Event> events;
    events.reserve(2 * n);
    vi ys;
    ys.reserve(2 * n);

    rep(i, 0, n) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        events.pb({x1, y1, y2, 1});
        events.pb({x2, y1, y2, -1});
        ys.pb(y1);
        ys.pb(y2);
    }

    sort(all(ys));
    ys.erase(unique(all(ys)), ys.end());
    sort(all(events));

    auto getY = [&](int y) {
        return int(lower_bound(all(ys), y) - ys.begin());
    };

    SegTree seg(ys);
    ll area = 0;
    int prevX = events[0].x;

    for (const auto &ev : events) {
        area += ll(ev.x - prevX) * seg.covered[1];
        prevX = ev.x;
        int l = getY(ev.y1);
        int r = getY(ev.y2) - 1;
        seg.update(1, 0, seg.n - 1, l, r, ev.delta);
    }

    cout << area << '\n';
    return 0;
}
