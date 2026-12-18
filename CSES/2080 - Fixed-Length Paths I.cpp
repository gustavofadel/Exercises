#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

int n, k;
vector<vi> adj;
ll ans = 0;

deque<int> dfs(int u, int p) {
    deque<int> cur = {1};
    for (int v : adj[u]) {
        if (v == p) continue;
        deque<int> child = dfs(v, u);
        child.push_front(0);
        if (sz(child) > sz(cur)) swap(cur, child);

        int lim = min(sz(child) - 1, k);
        rep(d, 0, lim + 1) {
            int need = k - d;
            if (need < sz(cur)) ans += 1LL * child[d] * cur[need];
        }
        rep(d, 0, sz(child)) cur[d] += child[d];
    }
    return cur;
}

int main() {
    fastio;
    cin >> n >> k;

    adj.assign(n + 1, vi());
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