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

struct Dinic {
    struct Edge {
        int to, rev, cap;
    };
    int n;
    vector<vector<Edge>> g;
    vi lvl, ptr;

    Dinic(int n) : n(n), g(n), lvl(n), ptr(n) {}

    int add_edge(int u, int v, int cap) {
        int id = sz(g[u]);
        g[u].pb({v, sz(g[v]), cap});
        g[v].pb({u, id, 0});
        return id;
    }

    bool bfs(int s, int t) {
        fill(all(lvl), -1);
        queue<int> q;
        lvl[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto &e : g[u]) {
                if (e.cap > 0 && lvl[e.to] == -1) {
                    lvl[e.to] = lvl[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return lvl[t] != -1;
    }

    int dfs(int u, int t, int pushed) {
        if (pushed == 0 || u == t) return pushed;
        for (int &cid = ptr[u]; cid < sz(g[u]); ++cid) {
            auto &e = g[u][cid];
            if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) {
                int tr = dfs(e.to, t, min(pushed, e.cap));
                if (tr > 0) {
                    e.cap -= tr;
                    g[e.to][e.rev].cap += tr;
                    return tr;
                }
            }
        }
        return 0;
    }

    int max_flow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(all(ptr), 0);
            while (int pushed = dfs(s, t, 1e9)) {
                flow += pushed;
            }
        }
        return flow;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;
    vi a(n), b(n);
    int sum_a = 0, sum_b = 0;
    rep(i, 0, n) {
        cin >> a[i];
        sum_a += a[i];
    }
    rep(j, 0, n) {
        cin >> b[j];
        sum_b += b[j];
    }
    if (sum_a != sum_b) {
        cout << -1 << '\n';
        return 0;
    }
    int S = 0, T = 2 * n + 1;
    Dinic dinic(2 * n + 2);
    rep(i, 0, n) dinic.add_edge(S, i + 1, a[i]);
    rep(j, 0, n) dinic.add_edge(n + j + 1, T, b[j]);
    vector<vi> edge_id(n, vi(n));
    rep(i, 0, n) {
        rep(j, 0, n) {
            edge_id[i][j] = dinic.add_edge(i + 1, n + j + 1, 1);
        }
    }
    if (dinic.max_flow(S, T) != sum_a) {
        cout << -1 << '\n';
        return 0;
    }
    rep(i, 0, n) {
        string row(n, '.');
        rep(j, 0, n) {
            if (dinic.g[i + 1][edge_id[i][j]].cap == 0) row[j] = 'X';
        }
        cout << row << '\n';
    }
    return 0;
}
