#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
using ll = long long;
using vi = vector<int>;

constexpr int OFF = 1000001;
constexpr int MAXY = 2000002;

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 2, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int sum(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }

    int range(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

struct Event {
    int x, type, y1, y2;
    bool operator<(const Event &o) const {
        return tie(x, type) < tie(o.x, o.type);
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Event> events;
    events.reserve(2 * n);

    rep(i, 0, n) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (y1 == y2) {
            events.pb({x1, 0, y1 + OFF, 0});
            events.pb({x2, 2, y1 + OFF, 0});
        } else {
            events.pb({x1, 1, y1 + OFF, y2 + OFF});
        }
    }

    sort(all(events));
    BIT bit(MAXY);
    ll ans = 0;

    for (const auto &ev : events) {
        if (ev.type == 0) bit.add(ev.y1, 1);
        else if (ev.type == 2) bit.add(ev.y1, -1);
        else ans += bit.range(ev.y1, ev.y2);
    }

    cout << ans << '\n';
    return 0;
}
