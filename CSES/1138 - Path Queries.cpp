#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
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

vector<vi> adj;
vi tin, tout;
int timer = 0;

void dfs(int u, int p) {
    tin[u] = ++timer;
    for (int v : adj[u]) {
        if (v != p) dfs(v, u);
    }
    tout[u] = timer;
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll val(n + 1);
    rep(i, 1, n + 1) cin >> val[i];

    adj.assign(n + 1, vi());
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    dfs(1, 0);

    BIT bit(n);
    rep(i, 1, n + 1) {
        bit.add(tin[i], val[i]);
        bit.add(tout[i] + 1, -val[i]);
    }

    while (q--) {
        int type, s;
        cin >> type >> s;
        if (type == 1) {
            ll x;
            cin >> x;
            ll delta = x - val[s];
            val[s] = x;
            bit.add(tin[s], delta);
            bit.add(tout[s] + 1, -delta);
        } else {
            cout << bit.query(tin[s]) << '\n';
        }
    }

    return 0;
}