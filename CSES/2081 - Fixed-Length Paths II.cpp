#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

int n, k1, k2;
vector<vi> adj;
ll ans = 0;

inline int getSuff(const deque<int> &dq, int idx) {
    if (idx <= 0) return dq[0];
    if (idx >= sz(dq)) return 0;
    return dq[idx];
}

deque<int> dfs(int u, int p) {
    deque<int> cur = {1};
    for (int v : adj[u]) {
        if (v == p) continue;
        deque<int> child = dfs(v, u);
        child.push_front(child[0]);
        if (sz(child) > sz(cur)) swap(cur, child);

        int m = sz(child);
        rep(d, 0, m) {
            int cnt = child[d] - (d + 1 < m ? child[d + 1] : 0);
            if (cnt > 0) {
                ans += 1LL * cnt * (getSuff(cur, k1 - d) - getSuff(cur, k2 - d + 1));
            }
        }
        rep(d, 0, m) cur[d] += child[d];
    }
    return cur;
}

int main() {
    fastio;
    cin >> n >> k1 >> k2;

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