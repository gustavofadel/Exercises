#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

constexpr ll NEG_INF = -4000000000000000000LL;

struct Line {
    ll a = 0, b = NEG_INF;
    inline ll eval(ll x) const { return a * x + b; }
};

struct LiChao {
    int n;
    vector<Line> tree;

    LiChao(int n) : n(n), tree(4 * (n + 1)) {}

    void addLine(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool leftBetter = nw.eval(l) > tree[node].eval(l);
        bool midBetter = nw.eval(mid) > tree[node].eval(mid);
        if (midBetter) swap(tree[node], nw);
        if (l == r) return;
        if (leftBetter != midBetter) addLine(node << 1, l, mid, nw);
        else addLine(node << 1 | 1, mid + 1, r, nw);
    }

    void addSegment(int node, int l, int r, int ql, int qr, Line nw) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            addLine(node, l, r, nw);
            return;
        }
        int mid = (l + r) >> 1;
        addSegment(node << 1, l, mid, ql, qr, nw);
        addSegment(node << 1 | 1, mid + 1, r, ql, qr, nw);
    }

    ll query(int node, int l, int r, int x) const {
        ll res = tree[node].eval(x);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (x <= mid) return max(res, query(node << 1, l, mid, x));
        return max(res, query(node << 1 | 1, mid + 1, r, x));
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    LiChao lc(m);
    rep(i, 0, n) {
        int x1, x2;
        ll y1, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        ll slope = (y2 - y1) / (x2 - x1);
        ll intercept = y1 - slope * x1;
        lc.addSegment(1, 0, m, x1, x2, {slope, intercept});
    }

    rep(x, 0, m + 1) {
        if (x) cout << ' ';
        ll ans = lc.query(1, 0, m, x);
        cout << (ans == NEG_INF ? -1 : ans);
    }
    cout << '\n';
    return 0;
}
