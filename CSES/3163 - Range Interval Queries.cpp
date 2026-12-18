#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
using vi = vector<int>;
using pii = pair<int, int>;

struct Event {
    int val, l, r, sign, idx;
};

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vector<pii> elems(n);
    rep(i, 0, n) {
        cin >> elems[i].first;
        elems[i].second = i + 1;
    }
    sort(all(elems));

    vector<Event> events;
    events.reserve(2 * q);
    rep(i, 0, q) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        events.pb({d, a, b, 1, i});
        events.pb({c - 1, a, b, -1, i});
    }

    sort(all(events), [](const Event &x, const Event &y) {
        return x.val < y.val;
    });

    BIT bit(n);
    vi ans(q, 0);
    int ptr = 0;

    for (const auto &ev : events) {
        while (ptr < n && elems[ptr].first <= ev.val) {
            bit.add(elems[ptr].second, 1);
            ptr++;
        }
        ans[ev.idx] += ev.sign * (bit.query(ev.r) - bit.query(ev.l - 1));
    }

    rep(i, 0, q) cout << ans[i] << '\n';
    return 0;
}