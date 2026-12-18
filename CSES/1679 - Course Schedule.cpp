#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1);
    vi indeg(n + 1, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        indeg[b]++;
    }

    queue<int> q;
    rep(i, 1, n + 1) {
        if (indeg[i] == 0) q.push(i);
    }

    vi order;
    order.reserve(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.pb(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    if (sz(order) < n) {
        cout << "IMPOSSIBLE\n";
    } else {
        rep(i, 0, n) cout << order[i] << (i + 1 == n ? '\n' : ' ');
    }

    return 0;
}