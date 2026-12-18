#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct Query {
    int type, a, b;
};

struct SegTree {
    int n;
    vi tree;

    SegTree(int n) : n(n), tree(2 * n, INT_MAX) {}

    void update(int p, int val) {
        p += n;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = min(tree[p << 1], tree[p << 1 | 1]);
        }
    }

    int query(int l, int r) {
        int res = INT_MAX;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, tree[l++]);
            if (!(r & 1)) res = min(res, tree[r--]);
        }
        return res;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi a(n + 1), coords;
    coords.reserve(n + q);
    rep(i, 1, n + 1) {
        cin >> a[i];
        coords.pb(a[i]);
    }

    vector<Query> queries(q);
    rep(i, 0, q) {
        cin >> queries[i].type >> queries[i].a >> queries[i].b;
        if (queries[i].type == 1) coords.pb(queries[i].b);
    }

    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    auto getId = [&](int x) {
        return int(lower_bound(all(coords), x) - coords.begin());
    };

    vector<set<int>> pos(sz(coords));
    rep(i, 1, n + 1) {
        a[i] = getId(a[i]);
        pos[a[i]].insert(i);
    }

    SegTree seg(n);
    rep(v, 0, sz(coords)) {
        auto &s = pos[v];
        for (auto it = s.begin(); it != s.end(); ++it) {
            auto nxtIt = next(it);
            int nxtPos = (nxtIt == s.end() ? n + 1 : *nxtIt);
            seg.update(*it - 1, nxtPos);
        }
    }

    for (const auto &qr : queries) {
        if (qr.type == 1) {
            int k = qr.a;
            int newVal = getId(qr.b);
            int oldVal = a[k];
            if (oldVal == newVal) continue;

            auto &oldSet = pos[oldVal];
            auto itOld = oldSet.find(k);
            auto nxtOld = next(itOld);
            int nxtOldPos = (nxtOld == oldSet.end() ? n + 1 : *nxtOld);
            if (itOld != oldSet.begin()) {
                seg.update(*prev(itOld) - 1, nxtOldPos);
            }
            oldSet.erase(itOld);

            a[k] = newVal;
            auto &newSet = pos[newVal];
            auto [itNew, inserted] = newSet.insert(k);
            auto nxtNew = next(itNew);
            int nxtNewPos = (nxtNew == newSet.end() ? n + 1 : *nxtNew);
            seg.update(k - 1, nxtNewPos);
            if (itNew != newSet.begin()) {
                seg.update(*prev(itNew) - 1, k);
            }
        } else {
            cout << (seg.query(qr.a - 1, qr.b - 1) > qr.b ? "YES\n" : "NO\n");
        }
    }

    return 0;
}