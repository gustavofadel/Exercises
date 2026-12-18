#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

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
};

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi a(n), vals(n);
    rep(i, 0, n) {
        cin >> a[i];
        vals[i] = a[i];
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    rep(i, 0, n) {
        a[i] = int(lower_bound(all(vals), a[i]) - vals.begin()) + 1;
    }

    BIT bit(sz(vals));
    ll inv = 0;
    int curSz = 0;

    rep(i, 0, n) {
        if (i >= k) {
            bit.add(a[i - k], -1);
            --curSz;
            inv -= bit.sum(a[i - k] - 1);
        }
        inv += curSz - bit.sum(a[i]);
        bit.add(a[i], 1);
        ++curSz;

        if (i >= k - 1) {
            if (i >= k) cout << ' ';
            cout << inv;
        }
    }
    cout << '\n';
    return 0;
}
