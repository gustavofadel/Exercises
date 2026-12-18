#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;
using pii = pair<int, int>;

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

    vi a(n + 1), coords(n);
    rep(i, 1, n + 1) {
        cin >> a[i];
        coords[i - 1] = a[i];
    }

    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    rep(i, 1, n + 1) {
        a[i] = int(lower_bound(all(coords), a[i]) - coords.begin());
    }

    vector<vector<pii>> queries(n + 1);
    rep(i, 0, q) {
        int l, r;
        cin >> l >> r;
        queries[r].pb({l, i});
    }

    BIT bit(n);
    vi lastPos(sz(coords), 0), ans(q);

    rep(r, 1, n + 1) {
        if (lastPos[a[r]] > 0) bit.add(lastPos[a[r]], -1);
        bit.add(r, 1);
        lastPos[a[r]] = r;

        for (auto &[l, idx] : queries[r]) {
            ans[idx] = bit.query(r) - bit.query(l - 1);
        }
    }

    rep(i, 0, q) cout << ans[i] << '\n';
    return 0;
}