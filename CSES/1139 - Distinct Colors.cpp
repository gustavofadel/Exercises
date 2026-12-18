#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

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

vector<vi> adj;
vi color, tin, tout, flat;
int timer = 0;

void dfs(int u, int p) {
    tin[u] = ++timer;
    flat[timer] = color[u];
    for (int v : adj[u]) {
        if (v != p) dfs(v, u);
    }
    tout[u] = timer;
}

int main() {
    fastio;
    int n;
    cin >> n;

    color.assign(n + 1, 0);
    vi coords(n);
    rep(i, 1, n + 1) {
        cin >> color[i];
        coords[i - 1] = color[i];
    }

    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());
    rep(i, 1, n + 1) {
        color[i] = int(lower_bound(all(coords), color[i]) - coords.begin());
    }

    adj.assign(n + 1, vi());
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    flat.assign(n + 1, 0);
    dfs(1, 0);

    vector<vi> queries(n + 1);
    rep(u, 1, n + 1) queries[tout[u]].pb(u);

    BIT bit(n);
    vi lastPos(sz(coords), 0), ans(n + 1);

    rep(r, 1, n + 1) {
        int c = flat[r];
        if (lastPos[c] > 0) bit.add(lastPos[c], -1);
        bit.add(r, 1);
        lastPos[c] = r;

        for (int u : queries[r]) {
            ans[u] = bit.query(r) - bit.query(tin[u] - 1);
        }
    }

    rep(i, 1, n + 1) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}