#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct RollbackDSU {
    vi parent, compSz;
    vector<pair<int, int>> history;
    int comps;

    RollbackDSU(int n) : parent(n + 1), compSz(n + 1, 1), comps(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) const {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    int snapshot() const {
        return sz(history);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (compSz[a] < compSz[b]) swap(a, b);
        history.pb({b, compSz[a]});
        parent[b] = a;
        compSz[a] += compSz[b];
        --comps;
    }

    void rollback(int snap) {
        while (sz(history) > snap) {
            auto [b, oldSz] = history.back();
            history.pop_back();
            int a = parent[b];
            parent[b] = b;
            compSz[a] = oldSz;
            ++comps;
        }
    }
};

vector<vector<pair<int, int>>> seg;
vi ans;

void addEdge(int node, int l, int r, int ql, int qr, pair<int, int> e) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        seg[node].pb(e);
        return;
    }
    int mid = (l + r) >> 1;
    addEdge(node << 1, l, mid, ql, qr, e);
    addEdge(node << 1 | 1, mid + 1, r, ql, qr, e);
}

void dfs(int node, int l, int r, RollbackDSU &dsu) {
    int snap = dsu.snapshot();
    for (auto [u, v] : seg[node]) dsu.unite(u, v);
    if (l == r) {
        ans[l] = dsu.comps;
    } else {
        int mid = (l + r) >> 1;
        dfs(node << 1, l, mid, dsu);
        dfs(node << 1 | 1, mid + 1, r, dsu);
    }
    dsu.rollback(snap);
}

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    map<pair<int, int>, int> active;
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        active[{a, b}] = 0;
    }

    seg.assign(4 * (k + 1), {});
    rep(t, 1, k + 1) {
        int type, a, b;
        cin >> type >> a >> b;
        if (a > b) swap(a, b);
        if (type == 1) {
            active[{a, b}] = t;
        } else {
            auto it = active.find({a, b});
            addEdge(1, 0, k, it->second, t - 1, {a, b});
            active.erase(it);
        }
    }

    for (const auto &[e, start] : active) {
        addEdge(1, 0, k, start, k, e);
    }

    ans.assign(k + 1, 0);
    RollbackDSU dsu(n);
    dfs(1, 0, k, dsu);

    rep(i, 0, k + 1) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
