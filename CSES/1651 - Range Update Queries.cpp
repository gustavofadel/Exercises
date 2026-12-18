#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

struct BIT {
    int n;
    vll tree;

    BIT(int n) : n(n), tree(n + 2, 0) {}

    void add(int i, ll v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    ll query(int i) {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll a(n + 1);
    rep(i, 1, n + 1) cin >> a[i];

    BIT bit(n);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            ll u;
            cin >> l >> r >> u;
            bit.add(l, u);
            bit.add(r + 1, -u);
        } else {
            int k;
            cin >> k;
            cout << a[k] + bit.query(k) << '\n';
        }
    }

    return 0;
}