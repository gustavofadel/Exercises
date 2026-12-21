#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
    }

    vi dfn(n + 1, 0), rev(n + 1, 0), par(n + 1, 0), edgeIdx(n + 1, 0);
    int timer = 0;
    vi dfsStk;
    dfsStk.pb(1);
    dfn[1] = ++timer;
    rev[timer] = 1;
    while (!dfsStk.empty()) {
        int u = dfsStk.back();
        if (edgeIdx[u] < sz(adj[u])) {
            int v = adj[u][edgeIdx[u]++];
            if (!dfn[v]) {
                dfn[v] = ++timer;
                rev[timer] = v;
                par[timer] = dfn[u];
                dfsStk.pb(v);
            }
        } else {
            dfsStk.pop_back();
        }
    }

    vector<vi> radj(timer + 1);
    rep(u, 1, n + 1) {
        if (!dfn[u]) continue;
        int du = dfn[u];
        for (int v : adj[u]) {
            if (dfn[v]) radj[dfn[v]].pb(du);
        }
    }

    vi sdom(timer + 1), idom(timer + 1, 0), dsu(timer + 1), best(timer + 1), domAux(timer + 1, 0);
    vector<vi> bucket(timer + 1);
    rep(i, 1, timer + 1) {
        sdom[i] = i;
        dsu[i] = i;
        best[i] = i;
    }

    vi compStk;
    auto findMin = [&](int u) -> int {
        if (dsu[u] == u) return u;
        compStk.clear();
        int x = u;
        while (dsu[dsu[x]] != dsu[x]) {
            compStk.pb(x);
            x = dsu[x];
        }
        int root = dsu[x];
        per(i, sz(compStk) - 1, 0) {
            int y = compStk[i];
            if (sdom[best[dsu[y]]] < sdom[best[y]]) {
                best[y] = best[dsu[y]];
            }
            dsu[y] = root;
        }
        return best[u];
    };

    per(w, timer, 2) {
        for (int v : radj[w]) {
            int cand = sdom[findMin(v)];
            if (cand < sdom[w]) sdom[w] = cand;
        }
        bucket[sdom[w]].pb(w);
        dsu[w] = par[w];
        for (int u : bucket[par[w]]) {
            int z = findMin(u);
            domAux[u] = (sdom[z] == sdom[u]) ? par[w] : z;
        }
        bucket[par[w]].clear();
    }

    rep(w, 2, timer + 1) {
        if (domAux[w] != sdom[w]) idom[w] = idom[domAux[w]];
        else idom[w] = sdom[w];
    }

    vi ans;
    for (int cur = dfn[n]; cur != 0; cur = idom[cur]) {
        ans.pb(rev[cur]);
    }
    sort(all(ans));
    cout << sz(ans) << '\n';
    rep(i, 0, sz(ans)) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
