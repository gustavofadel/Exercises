#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

constexpr int MAXS = 1000000;
constexpr ll INF = 4000000000000000000LL;

struct Line {
    ll m = 0, b = INF;
    inline ll eval(ll x) const { return m * x + b; }
};

struct LiChao {
    vector<Line> tree;

    LiChao(int n) : tree(4 * (n + 1)) {}

    void addLine(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool leftBetter = nw.eval(l) < tree[node].eval(l);
        bool midBetter = nw.eval(mid) < tree[node].eval(mid);
        if (midBetter) swap(tree[node], nw);
        if (l == r) return;
        if (leftBetter != midBetter) addLine(node << 1, l, mid, nw);
        else addLine(node << 1 | 1, mid + 1, r, nw);
    }

    ll query(int node, int l, int r, int x) const {
        ll res = tree[node].eval(x);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (x <= mid) return min(res, query(node << 1, l, mid, x));
        return min(res, query(node << 1 | 1, mid + 1, r, x));
    }
};

int main() {
    fastio;
    int n;
    ll x;
    cin >> n >> x;

    vector<int> s(n);
    vll f(n);
    rep(i, 0, n) cin >> s[i];
    rep(i, 0, n) cin >> f[i];

    LiChao lc(MAXS);
    lc.addLine(1, 1, MAXS, {x, 0});

    ll ans = 0;
    rep(i, 0, n) {
        ans = lc.query(1, 1, MAXS, s[i]);
        lc.addLine(1, 1, MAXS, {f[i], ans});
    }

    cout << ans << '\n';
    return 0;
}
