#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

vector<vi> adj;
vi sub;

void dfs(int u) {
    for (int v : adj[u]) {
        dfs(v);
        sub[u] += sub[v] + 1;
    }
}

int main() {
    fastio;
    int n;
    cin >> n;

    adj.assign(n + 1, vi());
    sub.assign(n + 1, 0);

    rep(i, 2, n + 1) {
        int boss;
        cin >> boss;
        adj[boss].pb(i);
    }

    dfs(1);
    rep(i, 1, n + 1) cout << sub[i] << (i == n ? '\n' : ' ');
    return 0;
}