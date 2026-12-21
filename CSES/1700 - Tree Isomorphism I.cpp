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

int encodeTree(int n, const vector<vi>& adj, int root, map<vi, int>& mp) {
    vi parent(n + 1, 0);
    vi order;
    order.reserve(n);
    order.pb(root);
    parent[root] = -1;
    rep(idx, 0, sz(order)) {
        int u = order[idx];
        for (int v : adj[u]) {
            if (parent[v] == 0) {
                parent[v] = u;
                order.pb(v);
            }
        }
    }

    vi id(n + 1, 0);
    per(idx, n - 1, 0) {
        int u = order[idx];
        vi children;
        for (int v : adj[u]) {
            if (v != parent[u]) children.pb(id[v]);
        }
        sort(all(children));
        auto it = mp.find(children);
        if (it == mp.end()) {
            int newId = sz(mp) + 1;
            mp.emplace(move(children), newId);
            id[u] = newId;
        } else {
            id[u] = it->second;
        }
    }
    return id[root];
}

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vi> adj1(n + 1), adj2(n + 1);
        rep(i, 0, n - 1) {
            int a, b;
            cin >> a >> b;
            adj1[a].pb(b);
            adj1[b].pb(a);
        }
        rep(i, 0, n - 1) {
            int a, b;
            cin >> a >> b;
            adj2[a].pb(b);
            adj2[b].pb(a);
        }
        map<vi, int> mp;
        int h1 = encodeTree(n, adj1, 1, mp);
        int h2 = encodeTree(n, adj2, 1, mp);
        cout << (h1 == h2 ? "YES\n" : "NO\n");
    }
    return 0;
}
