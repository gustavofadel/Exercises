#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

constexpr ll INF = 4000000000000000000LL;

struct Edge {
    int to, rev, cap;
    ll cost;
    bool orig;
};

struct MinCostFlow {
    int n;
    vector<vector<Edge>> adj;

    MinCostFlow(int n) : n(n), adj(n + 1) {}

    void addEdge(int u, int v, int cap, ll cost) {
        Edge a{v, sz(adj[v]), cap, cost, true};
        Edge b{u, sz(adj[u]), 0, -cost, false};
        adj[u].pb(a);
        adj[v].pb(b);
    }

    pair<int, ll> minCostFlow(int s, int t, int maxFlow) {
        vll pot(n + 1, 0), dist(n + 1);
        vi pv(n + 1), pe(n + 1);
        int flow = 0;
        ll totalCost = 0;

        while (flow < maxFlow) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
            pq.push({0, s});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;
                rep(i, 0, sz(adj[u])) {
                    const auto &e = adj[u][i];
                    if (e.cap <= 0) continue;
                    ll nd = d + e.cost + pot[u] - pot[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[t] == INF) break;
            rep(i, 1, n + 1) {
                if (dist[i] < INF) pot[i] += dist[i];
            }

            int push = maxFlow - flow;
            for (int v = t; v != s; v = pv[v]) {
                push = min(push, adj[pv[v]][pe[v]].cap);
            }
            flow += push;
            totalCost += ll(push) * pot[t];

            for (int v = t; v != s; v = pv[v]) {
                auto &e = adj[pv[v]][pe[v]];
                e.cap -= push;
                adj[v][e.rev].cap += push;
            }
        }

        return {flow, totalCost};
    }
};

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    MinCostFlow mcf(n);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        mcf.addEdge(a, b, 1, 1);
    }

    auto [flow, cost] = mcf.minCostFlow(1, n, k);
    if (flow < k) {
        cout << -1 << '\n';
        return 0;
    }

    cout << cost << '\n';
    rep(day, 0, k) {
        vi path = {1};
        int u = 1;
        while (u != n) {
            for (auto &e : mcf.adj[u]) {
                if (e.orig && e.cap == 0) {
                    e.cap = 1;
                    u = e.to;
                    path.pb(u);
                    break;
                }
            }
        }
        cout << sz(path) << '\n';
        rep(i, 0, sz(path)) {
            if (i) cout << ' ';
            cout << path[i];
        }
        cout << '\n';
    }

    return 0;
}
