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

struct Edge {
    int to;
    int id;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb({b, i});
        adj[b].pb({a, i});
    }

    vi tin(n + 1, 0), low(n + 1, 0), par(n + 1, 0), it(n + 1, 0);
    vector<char> usedEdge(m, 0);
    vector<pair<int, int>> ans;
    ans.reserve(m);

    int timer = 0;
    bool hasBridge = false;

    vi st;
    st.reserve(n);
    tin[1] = low[1] = ++timer;
    st.pb(1);

    while (!st.empty()) {
        int u = st.back();
        if (it[u] < sz(adj[u])) {
            Edge e = adj[u][it[u]++];
            if (usedEdge[e.id]) continue;
            usedEdge[e.id] = 1;
            int v = e.to;
            if (tin[v] == 0) {
                ans.pb({u, v});
                par[v] = u;
                tin[v] = low[v] = ++timer;
                st.pb(v);
            } else {
                ans.pb({u, v});
                low[u] = min(low[u], tin[v]);
            }
        } else {
            st.pop_back();
            int p = par[u];
            if (p != 0) {
                low[p] = min(low[p], low[u]);
                if (low[u] > tin[p]) hasBridge = true;
            }
        }
    }

    if (timer < n || hasBridge) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    for (auto &e : ans) {
        cout << e.first << ' ' << e.second << '\n';
    }
    return 0;
}
