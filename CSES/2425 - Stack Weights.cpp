#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct LazySegTree {
    int n;
    vi mn, mx, lazy;

    LazySegTree(int n) : n(n), mn(4 * n + 4, 0), mx(4 * n + 4, 0), lazy(4 * n + 4, 0) {}

    void apply(int node, int val) {
        mn[node] += val;
        mx[node] += val;
        lazy[node] += val;
    }

    void push(int node) {
        if (lazy[node] != 0) {
            apply(node << 1, lazy[node]);
            apply(node << 1 | 1, lazy[node]);
            lazy[node] = 0;
        }
    }

    void update(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) {
            apply(node, val);
            return;
        }
        push(node);
        int mid = (l + r) >> 1;
        if (ql <= mid) update(node << 1, l, mid, ql, qr, val);
        if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, val);
        mn[node] = min(mn[node << 1], mn[node << 1 | 1]);
        mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
    }

    void addPrefix(int pos, int val) {
        update(1, 1, n, 1, pos, val);
    }
};

int main() {
    fastio;
    int n;
    cin >> n;
    LazySegTree seg(n);
    rep(i, 0, n) {
        int c, s;
        cin >> c >> s;
        seg.addPrefix(c, s == 1 ? 1 : -1);
        if (seg.mn[1] >= 0) cout << ">\n";
        else if (seg.mx[1] <= 0) cout << "<\n";
        else cout << "?\n";
    }
    return 0;
}
