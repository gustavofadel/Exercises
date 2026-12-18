#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using vi = vector<int>;

const int MOD = 1e9 + 7;

struct BIT {
    int n;
    vi tree;
    BIT(int n) : n(n), tree(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) {
            tree[i] += v;
            if (tree[i] >= MOD) tree[i] -= MOD;
        }
    }
    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) {
            s += tree[i];
            if (s >= MOD) s -= MOD;
        }
        return s;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vi a(n);
    rep(i, 0, n) cin >> a[i];

    vi coords = a;
    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    BIT bit(sz(coords));
    int ans = 0;

    rep(i, 0, n) {
        int id = int(lower_bound(all(coords), a[i]) - coords.begin()) + 1;
        int ways = (1 + bit.query(id - 1)) % MOD;
        bit.add(id, ways);
        ans += ways;
        if (ans >= MOD) ans -= MOD;
    }

    cout << ans << '\n';
    return 0;
}