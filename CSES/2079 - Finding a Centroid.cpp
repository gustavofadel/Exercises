#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

int n;
vector<vi> adj;
vi subSize;

void dfs(int u, int p) {
    subSize[u] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        subSize[u] += subSize[v];
    }
}

int findCentroid(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;
        if (subSize[v] * 2 > n) return findCentroid(v, u);
    }
    return u;
}

int main() {
    fastio;
    cin >> n;

    adj.assign(n + 1, vi());
    subSize.assign(n + 1, 0);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    dfs(1, 0);
    cout << findCentroid(1, 0) << '\n';
    return 0;
}