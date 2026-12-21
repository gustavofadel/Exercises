#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    cin >> n;

    vector<vi> adj(n + 1);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    int root = 1;
    rep(i, 1, n + 1) {
        if (sz(adj[i]) >= 2) {
            root = i;
            break;
        }
    }

    vi leaves;
    vi parent(n + 1, 0), idx(n + 1, 0), stk;
    stk.pb(root);
    parent[root] = -1;
    while (!stk.empty()) {
        int u = stk.back();
        if (idx[u] == 0 && sz(adj[u]) == 1) {
            leaves.pb(u);
        }
        if (idx[u] < sz(adj[u])) {
            int v = adj[u][idx[u]++];
            if (v != parent[u]) {
                parent[v] = u;
                stk.pb(v);
            }
        } else {
            stk.pop_back();
        }
    }

    int leafCnt = sz(leaves);
    int k = (leafCnt + 1) / 2;
    int half = leafCnt / 2;
    cout << k << '\n';
    rep(i, 0, k) {
        cout << leaves[i] << ' ' << leaves[i + half] << '\n';
    }
    return 0;
}
