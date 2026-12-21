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

constexpr int INF = 1e9;

int main() {
    fastio;
    int n, d;
    cin >> n >> d;

    vector<vi> adj(n + 1);
    rep(i, 0, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    vi parent(n + 1, 0), order;
    order.reserve(n);
    order.pb(1);
    parent[1] = -1;
    rep(idx, 0, sz(order)) {
        int u = order[idx];
        for (int v : adj[u]) {
            if (parent[v] == 0) {
                parent[v] = u;
                order.pb(v);
            }
        }
    }

    vi bestDist(n + 1, INF), bestNode(n + 1, -1), chosen(n + 1, 0);
    vector<pair<int, int>> ch;
    per(idx, n - 1, 0) {
        int u = order[idx];
        ch.clear();
        for (int v : adj[u]) {
            if (v != parent[u] && bestDist[v] < INF) {
                ch.pb({bestDist[v] + 1, bestNode[v]});
            }
        }
        sort(all(ch));
        int k = sz(ch);
        if (k > 0) {
            int p = 0;
            while (p + 1 < k && ch[p].first + ch[p + 1].first < d) {
                chosen[ch[p].second] = 0;
                ++p;
            }
            bestDist[u] = ch[p].first;
            bestNode[u] = ch[p].second;
        }
        if (bestDist[u] >= d) {
            chosen[u] = 1;
            bestDist[u] = 0;
            bestNode[u] = u;
        }
    }

    vi ans;
    rep(i, 1, n + 1) {
        if (chosen[i]) ans.pb(i);
    }

    cout << sz(ans) << '\n';
    rep(i, 0, sz(ans)) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
