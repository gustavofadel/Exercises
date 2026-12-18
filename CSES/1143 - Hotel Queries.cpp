#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct SegTree {
    int n;
    vi tree;

    SegTree(const vi &a) : n((int)a.size()), tree(4 * n) {
        build(1, 0, n - 1, a);
    }

    void build(int node, int l, int r, const vi &a) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        tree[node] = max(tree[node << 1], tree[node << 1 | 1]);
    }

    int queryAndUpdate(int node, int l, int r, int need) {
        if (tree[node] < need) return 0;
        if (l == r) {
            tree[node] -= need;
            return l + 1;
        }
        int mid = (l + r) >> 1;
        int res;
        if (tree[node << 1] >= need) {
            res = queryAndUpdate(node << 1, l, mid, need);
        } else {
            res = queryAndUpdate(node << 1 | 1, mid + 1, r, need);
        }
        tree[node] = max(tree[node << 1], tree[node << 1 | 1]);
        return res;
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vi h(n);
    rep(i, 0, n) cin >> h[i];

    SegTree seg(h);

    rep(i, 0, m) {
        int r;
        cin >> r;
        cout << seg.queryAndUpdate(1, 0, n - 1, r) << (i + 1 == m ? '\n' : ' ');
    }

    return 0;
}