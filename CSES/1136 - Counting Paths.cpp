#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

const int MAXN = 200005;
const int LOG = 19;

vector<vi> adj;
int up[LOG][MAXN], depth[MAXN], diff[MAXN];

void dfsInit(int u, int p) {
    up[0][u] = p;
    rep(k, 1, LOG) up[k][u] = up[k - 1][up[k - 1][u]];
    for (int v : adj[u]) {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        dfsInit(v, u);
    }
}

int getLCA(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int d = depth[a] - depth[b];
    rep(k, 0, LOG) {
        if (d & (1 << k)) a = up[k][a];
    }
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][a] != up[k][b]) {
            a = up[k][a];
            b = up[k][b];
        }
    }
    return up[0][a];
}

void dfsSum(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;
        dfsSum(v, u);
        diff[u] += diff[v];
    }
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vi());
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    dfsInit(1, 0);

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        int lca = getLCA(a, b);
        diff[a]++;
        diff[b]++;
        diff[lca]--;
        if (up[0][lca] != 0) diff[up[0][lca]]--;
    }

    dfsSum(1, 0);
    rep(i, 1, n + 1) cout << diff[i] << (i == n ? '\n' : ' ');
    return 0;
}