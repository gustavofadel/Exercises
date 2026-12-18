#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

const ll INF = 4e18;

struct Edge {
    int to, rev;
    ll cap;
};

struct Dinic {
    int n;
    vector<vector<Edge>> adj;
    vi level, ptr;

    Dinic(int n) : n(n), adj(n + 1), level(n + 1), ptr(n + 1) {}

    void addEdge(int u, int v, ll cap) {
        adj[u].pb({v, sz(adj[v]), cap});
        adj[v].pb({u, sz(adj[u]) - 1, 0});
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto &e : adj[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }

    ll dfs(int u, int t, ll pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int &cid = ptr[u]; cid < sz(adj[u]); ++cid) {
            auto &e = adj[u][cid];
            if (level[e.to] != level[u] + 1 || e.cap == 0) continue;
            ll tr = dfs(e.to, t, min(pushed, e.cap));
            if (tr == 0) continue;
            e.cap -= tr;
            adj[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    }

    ll maxFlow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (ll pushed = dfs(s, t, INF)) {
                flow += pushed;
            }
        }
        return flow;
    }
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    Dinic dinic(n);
    rep(i, 0, m) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        dinic.addEdge(a, b, c);
    }

    cout << dinic.maxFlow(1, n) << '\n';
    return 0;
}