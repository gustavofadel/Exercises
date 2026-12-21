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

constexpr ll INF = 1e18;

struct MinCostMaxFlow {
    struct Edge {
        int to, rev, cap;
        ll cost;
    };
    int n;
    vector<vector<Edge>> g;
    vll pot, dist;
    vi pv, pe, vis;

    MinCostMaxFlow(int n) : n(n), g(n), pot(n, 0), dist(n), pv(n), pe(n), vis(n) {}

    int add_edge(int u, int v, int cap, ll cost) {
        int id = sz(g[u]);
        g[u].pb({v, sz(g[v]), cap, cost});
        g[v].pb({u, id, 0, -cost});
        return id;
    }

    pair<int, ll> run(int s, int t) {
        int total_flow = 0;
        ll total_cost = 0;
        while (true) {
            fill(all(dist), INF);
            fill(all(vis), 0);
            dist[s] = 0;
            rep(it, 0, n) {
                int u = -1;
                rep(i, 0, n) {
                    if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
                }
                if (u == -1 || dist[u] == INF) break;
                vis[u] = 1;
                rep(i, 0, sz(g[u])) {
                    const auto &e = g[u][i];
                    if (e.cap > 0) {
                        ll nd = dist[u] + e.cost + pot[u] - pot[e.to];
                        if (nd < dist[e.to]) {
                            dist[e.to] = nd;
                            pv[e.to] = u;
                            pe[e.to] = i;
                        }
                    }
                }
            }
            if (dist[t] == INF) break;
            rep(i, 0, n) {
                if (dist[i] < INF) pot[i] += dist[i];
            }
            int pushed = 1e9;
            for (int v = t; v != s; v = pv[v]) {
                pushed = min(pushed, g[pv[v]][pe[v]].cap);
            }
            total_flow += pushed;
            total_cost += (ll)pushed * pot[t];
            for (int v = t; v != s; v = pv[v]) {
                auto &e = g[pv[v]][pe[v]];
                e.cap -= pushed;
                g[v][e.rev].cap += pushed;
            }
        }
        return {total_flow, total_cost};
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
    vector<vi> c(n, vi(n));
    rep(i, 0, n) rep(j, 0, n) cin >> c[i][j];
    if (sum_a != sum_b) {
        cout << -1 << '\n';
        return 0;
    }
    constexpr ll SHIFT = 1000;
    int S = 0, T = 2 * n + 1;
    MinCostMaxFlow mcmf(2 * n + 2);
    rep(i, 0, n) mcmf.add_edge(S, i + 1, a[i], 0);
    rep(j, 0, n) mcmf.add_edge(n + j + 1, T, b[j], 0);
    vector<vi> edge_id(n, vi(n));
    rep(i, 0, n) {
        rep(j, 0, n) {
            edge_id[i][j] = mcmf.add_edge(i + 1, n + j + 1, 1, SHIFT - c[i][j]);
        }
    }
    auto [flow, min_cost] = mcmf.run(S, T);
    if (flow != sum_a) {
        cout << -1 << '\n';
        return 0;
    }
    ll max_coins = (ll)flow * SHIFT - min_cost;
    cout << max_coins << '\n';
    rep(i, 0, n) {
        string row(n, '.');
        rep(j, 0, n) {
            if (mcmf.g[i + 1][edge_id[i][j]].cap == 0) row[j] = 'X';
        }
        cout << row << '\n';
    }
    return 0;
}
