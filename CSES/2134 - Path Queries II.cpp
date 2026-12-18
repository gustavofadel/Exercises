#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

struct SegTree {
    int n;
    vi tree;

    SegTree(int n = 0) : n(n), tree(2 * n, 0) {}

    void build(const vi &a) {
        rep(i, 0, n) tree[n + i] = a[i];
        for (int i = n - 1; i > 0; --i) {
            tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    void update(int p, int val) {
        p += n;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = max(tree[p << 1], tree[p << 1 | 1]);
        }
    }

    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tree[l++]);
            if (!(r & 1)) res = max(res, tree[r--]);
        }
        return res;
    }
};

vector<vi> adj;
vi parentNode, depth, heavy, head, pos;
int curPos = 0;

int dfsSize(int u, int p) {
    parentNode[u] = p;
    int subSize = 1, maxChild = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        int childSize = dfsSize(v, u);
        subSize += childSize;
        if (childSize > maxChild) {
            maxChild = childSize;
            heavy[u] = v;
        }
    }
    return subSize;
}

void dfsDecomp(int u, int h) {
    head[u] = h;
    pos[u] = curPos++;
    if (heavy[u] != 0) dfsDecomp(heavy[u], h);
    for (int v : adj[u]) {
        if (v != parentNode[u] && v != heavy[u]) {
            dfsDecomp(v, v);
        }
    }
}

int queryPath(int a, int b, SegTree &seg) {
    int res = 0;
    while (head[a] != head[b]) {
        if (depth[head[a]] < depth[head[b]]) swap(a, b);
        res = max(res, seg.query(pos[head[a]], pos[a]));
        a = parentNode[head[a]];
    }
    if (depth[a] > depth[b]) swap(a, b);
    res = max(res, seg.query(pos[a], pos[b]));
    return res;
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi val(n + 1);
    rep(i, 1, n + 1) cin >> val[i];

    adj.assign(n + 1, vi());
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    parentNode.assign(n + 1, 0);
    depth.assign(n + 1, 0);
    heavy.assign(n + 1, 0);
    head.assign(n + 1, 0);
    pos.assign(n + 1, 0);

    dfsSize(1, 0);
    dfsDecomp(1, 1);

    vi base(n);
    rep(i, 1, n + 1) base[pos[i]] = val[i];

    SegTree seg(n);
    seg.build(base);

    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;
        if (type == 1) {
            seg.update(pos[a], b);
        } else {
            cout << queryPath(a, b, seg) << ' ';
        }
    }
    cout << '\n';
    return 0;
}