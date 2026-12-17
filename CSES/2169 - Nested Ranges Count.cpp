#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct Range {
    int l, r, idx;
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
    int n;
    cin >> n;

    vector<Range> a(n);
    vi coords(n);
    rep(i, 0, n) {
        cin >> a[i].l >> a[i].r;
        a[i].idx = i;
        coords[i] = a[i].r;
    }

    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    auto getId = [&](int x) {
        return int(lower_bound(all(coords), x) - coords.begin()) + 1;
    };

    sort(all(a), [](const Range &x, const Range &y) {
        if (x.l != y.l) return x.l < y.l;
        return x.r > y.r;
    });

    int m = sz(coords);
    vi contains(n), contained(n);

    BIT bit1(m);
    for (int i = n - 1; i >= 0; --i) {
        int id = getId(a[i].r);
        contains[a[i].idx] = bit1.query(id);
        bit1.add(id, 1);
    }

    BIT bit2(m);
    rep(i, 0, n) {
        int id = getId(a[i].r);
        contained[a[i].idx] = i - bit2.query(id - 1);
        bit2.add(id, 1);
    }

    rep(i, 0, n) cout << contains[i] << (i + 1 == n ? '\n' : ' ');
    rep(i, 0, n) cout << contained[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}