#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct PotentialDSU {
    vi parent, comp_sz;
    vll diff;

    PotentialDSU(int n) : parent(n), comp_sz(n, 1), diff(n, 0) {
        iota(all(parent), 0);
    }

    int find(int u) {
        if (parent[u] == u) return u;
        int r = find(parent[u]);
        diff[u] += diff[parent[u]];
        return parent[u] = r;
    }

    bool unite(int u, int v, ll s) {
        int ru = find(u);
        int rv = find(v);
        if (ru == rv) return diff[v] - diff[u] == s;
        if (comp_sz[ru] < comp_sz[rv]) {
            swap(u, v);
            swap(ru, rv);
            s = -s;
        }
        parent[rv] = ru;
        diff[rv] = s + diff[u] - diff[v];
        comp_sz[ru] += comp_sz[rv];
        return true;
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    PotentialDSU dsu(n + 1);
    rep(i, 0, m) {
        int l, r;
        ll s;
        cin >> l >> r >> s;
        if (!dsu.unite(l - 1, r, s)) {
            cout << "NO\n";
            return 0;
        }
    }

    vll p(n + 1);
    rep(i, 0, n + 1) {
        dsu.find(i);
        p[i] = dsu.diff[i];
    }

    cout << "YES\n";
    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        cout << p[i] - p[i - 1];
    }
    cout << '\n';
    return 0;
}
