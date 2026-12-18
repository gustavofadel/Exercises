#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
using vi = vector<int>;

constexpr int MAXN = 50000;

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n);
    vi indeg(n, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a].pb(b);
        ++indeg[b];
    }

    vi order;
    order.reserve(n);
    queue<int> q;
    rep(i, 0, n) {
        if (indeg[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.pb(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }

    vector<bitset<MAXN>> reach(n);
    per(i, n - 1, 0) {
        int u = order[i];
        reach[u].set(u);
        for (int v : adj[u]) {
            reach[u] |= reach[v];
        }
    }

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << reach[i].count();
    }
    cout << '\n';
    return 0;
}
