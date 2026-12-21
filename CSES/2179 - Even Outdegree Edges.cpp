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

    vector<char> vis(n + 1, 0), parity(n + 1, 0), usedEdge(m, 0);
    vi par(n + 1, 0), it(n + 1, 0);
    vector<pair<int, int>> ans;
    ans.reserve(m);
    vi st;
    st.reserve(n);

    rep(root, 1, n + 1) {
        if (vis[root]) continue;
        vis[root] = 1;
        st.pb(root);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < sz(adj[u])) {
                Edge e = adj[u][it[u]++];
                if (usedEdge[e.id]) continue;
                usedEdge[e.id] = 1;
                int v = e.to;
                if (!vis[v]) {
                    vis[v] = 1;
                    par[v] = u;
                    st.pb(v);
                } else {
                    ans.pb({u, v});
                    parity[u] ^= 1;
                }
            } else {
                st.pop_back();
                int p = par[u];
                if (p != 0) {
                    if (parity[u]) {
                        ans.pb({u, p});
                        parity[u] ^= 1;
                    } else {
                        ans.pb({p, u});
                        parity[p] ^= 1;
                    }
                }
            }
        }
        if (parity[root]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    for (auto &e : ans) {
        cout << e.first << ' ' << e.second << '\n';
    }
    return 0;
}
