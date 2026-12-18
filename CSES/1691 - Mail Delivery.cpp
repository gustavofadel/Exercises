#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;
using pii = pair<int, int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vector<pii>> adj(n + 1);
    vi deg(n + 1, 0);

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb({b, i});
        adj[b].pb({a, i});
        deg[a]++;
        deg[b]++;
    }

    rep(i, 1, n + 1) {
        if (deg[i] % 2 != 0) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    vector<bool> usedEdge(m, false);
    vi st, path;
    st.pb(1);

    while (!st.empty()) {
        int u = st.back();
        while (!adj[u].empty() && usedEdge[adj[u].back().second]) {
            adj[u].pop_back();
        }
        if (!adj[u].empty()) {
            auto [v, id] = adj[u].back();
            adj[u].pop_back();
            usedEdge[id] = true;
            st.pb(v);
        } else {
            path.pb(u);
            st.pop_back();
        }
    }

    if (sz(path) != m + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    rep(i, 0, sz(path)) cout << path[i] << (i + 1 == sz(path) ? '\n' : ' ');
    return 0;
}