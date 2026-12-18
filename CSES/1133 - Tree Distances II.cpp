#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int n;
vector<vi> adj;
vi subSize;
vll ans;

void dfs1(int u, int p, int d) {
    subSize[u] = 1;
    ans[1] += d;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs1(v, u, d + 1);
        subSize[u] += subSize[v];
    }
}

void dfs2(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;
        ans[v] = ans[u] + n - 2LL * subSize[v];
        dfs2(v, u);
    }
}

int main() {
    fastio;
    cin >> n;

    adj.assign(n + 1, vi());
    subSize.assign(n + 1, 0);
    ans.assign(n + 1, 0);

    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    dfs1(1, 0, 0);
    dfs2(1, 0);

    rep(i, 1, n + 1) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}