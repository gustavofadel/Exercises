#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

constexpr int MAXN = 50000;

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    vector<vi> adj(n), radj(n);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a].pb(b);
        radj[b].pb(a);
    }

    vector<uint8_t> vis(n, 0);
    vi order;
    order.reserve(n);

    rep(s, 0, n) {
        if (vis[s]) continue;
        vector<pair<int, int>> st = {{s, 0}};
        vis[s] = 1;
        while (!st.empty()) {
            auto &[u, idx] = st.back();
            if (idx < sz(adj[u])) {
                int v = adj[u][idx++];
                if (!vis[v]) {
                    vis[v] = 1;
                    st.pb({v, 0});
                }
            } else {
                order.pb(u);
                st.pop_back();
            }
        }
    }

    vi comp(n, -1);
    int numComp = 0;
    per(i, n - 1, 0) {
        int s = order[i];
        if (comp[s] != -1) continue;
        vi st = {s};
        comp[s] = numComp;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : radj[u]) {
                if (comp[v] == -1) {
                    comp[v] = numComp;
                    st.pb(v);
                }
            }
        }
        ++numComp;
    }

    vector<vi> dag(numComp);
    rep(u, 0, n) {
        for (int v : adj[u]) {
            if (comp[u] != comp[v]) dag[comp[u]].pb(comp[v]);
        }
    }
    rep(c, 0, numComp) {
        sort(all(dag[c]));
        dag[c].erase(unique(all(dag[c])), dag[c].end());
    }

    vector<bitset<MAXN>> reach(numComp);
    per(c, numComp - 1, 0) {
        reach[c].set(c);
        for (int to : dag[c]) {
            reach[c] |= reach[to];
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        cout << (reach[comp[a]].test(comp[b]) ? "YES\n" : "NO\n");
    }

    return 0;
}
