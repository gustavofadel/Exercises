#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;
using pii = pair<int, int>;

struct Edge {
    int to, rev, cap;
};

struct Dinic {
    int n;
    vector<vector<Edge>> adj;
    vi level, ptr;

    Dinic(int n) : n(n), adj(n + 1), level(n + 1), ptr(n + 1) {}

    void addUndirectedEdge(int u, int v) {
        adj[u].pb({v, sz(adj[v]), 1});
        adj[v].pb({u, sz(adj[u]) - 1, 1});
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

    int dfs(int u, int t, int pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int &cid = ptr[u]; cid < sz(adj[u]); ++cid) {
            auto &e = adj[u][cid];
            if (level[e.to] != level[u] + 1 || e.cap == 0) continue;
            int tr = dfs(e.to, t, min(pushed, e.cap));
            if (tr == 0) continue;
            e.cap -= tr;
            adj[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    }

    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (int pushed = dfs(s, t, INT_MAX)) {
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
    vector<pii> streets(m);
    rep(i, 0, m) {
        cin >> streets[i].first >> streets[i].second;
        dinic.addUndirectedEdge(streets[i].first, streets[i].second);
    }

    int minCut = dinic.maxFlow(1, n);

    vector<bool> vis(n + 1, false);
    queue<int> q;
    vis[1] = true;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (const auto &e : dinic.adj[u]) {
            if (e.cap > 0 && !vis[e.to]) {
                vis[e.to] = true;
                q.push(e.to);
            }
        }
    }

    cout << minCut << '\n';
    for (auto &[u, v] : streets) {
        if (vis[u] != vis[v]) {
            cout << u << ' ' << v << '\n';
        }
    }

    return 0;
}