#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

constexpr int MOD = 1000000007;

struct DSU {
    vi parent, sz;

    DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    DSU dsu(n);
    int ans = 1;
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        if (!dsu.unite(a, b)) {
            ans += ans;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
