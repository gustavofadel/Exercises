#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

vector<vi> adj;
vector<bool> matched;
int ans = 0;

void dfs(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        if (!matched[u] && !matched[v]) {
            matched[u] = matched[v] = true;
            ans++;
        }
    }
}

int main() {
    fastio;
    int n;
    cin >> n;

    adj.assign(n + 1, vi());
    matched.assign(n + 1, false);

    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    dfs(1, 0);
    cout << ans << '\n';
    return 0;
}