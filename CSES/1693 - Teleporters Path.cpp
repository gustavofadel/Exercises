#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1);
    vi indeg(n + 1, 0), outdeg(n + 1, 0);

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        outdeg[a]++;
        indeg[b]++;
    }

    if (outdeg[1] - indeg[1] != 1 || indeg[n] - outdeg[n] != 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    rep(i, 2, n) {
        if (indeg[i] != outdeg[i]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    vi st, path;
    st.pb(1);

    while (!st.empty()) {
        int u = st.back();
        if (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();
            st.pb(v);
        } else {
            path.pb(u);
            st.pop_back();
        }
    }

    reverse(all(path));

    if (sz(path) != m + 1 || path.back() != n) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    rep(i, 0, sz(path)) cout << path[i] << (i + 1 == sz(path) ? '\n' : ' ');
    return 0;
}