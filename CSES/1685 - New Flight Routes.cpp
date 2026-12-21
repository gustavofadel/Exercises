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
    int n, m;
    cin >> n >> m;

    vector<vi> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
    }

    vi tin(n + 1, 0), low(n + 1, 0), inStk(n + 1, 0), comp(n + 1, -1);
    vi edgeIdx(n + 1, 0), dfsStk, tarjanStk, repNode;
    int timer = 0, sccCnt = 0;

    rep(start, 1, n + 1) {
        if (tin[start]) continue;
        tin[start] = low[start] = ++timer;
        inStk[start] = 1;
        tarjanStk.pb(start);
        dfsStk.pb(start);
        while (!dfsStk.empty()) {
            int u = dfsStk.back();
            if (edgeIdx[u] < sz(adj[u])) {
                int v = adj[u][edgeIdx[u]++];
                if (!tin[v]) {
                    tin[v] = low[v] = ++timer;
                    inStk[v] = 1;
                    tarjanStk.pb(v);
                    dfsStk.pb(v);
                } else if (inStk[v]) {
                    low[u] = min(low[u], tin[v]);
                }
            } else {
                dfsStk.pop_back();
                if (!dfsStk.empty()) {
                    int p = dfsStk.back();
                    low[p] = min(low[p], low[u]);
                }
                if (low[u] == tin[u]) {
                    int cid = sccCnt++;
                    repNode.pb(u);
                    while (true) {
                        int x = tarjanStk.back();
                        tarjanStk.pop_back();
                        inStk[x] = 0;
                        comp[x] = cid;
                        if (x == u) break;
                    }
                }
            }
        }
    }

    if (sccCnt == 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<vi> dag(sccCnt);
    vi indeg(sccCnt, 0), outdeg(sccCnt, 0);
    rep(u, 1, n + 1) {
        int cu = comp[u];
        for (int v : adj[u]) {
            int cv = comp[v];
            if (cu != cv) dag[cu].pb(cv);
        }
    }
    rep(c, 0, sccCnt) {
        sort(all(dag[c]));
        dag[c].erase(unique(all(dag[c])), dag[c].end());
        outdeg[c] = sz(dag[c]);
        for (int v : dag[c]) ++indeg[v];
    }

    vi vis(sccCnt, 0), dagPtr(sccCnt, 0);
    auto findSink = [&](int start) -> int {
        if (vis[start]) return -1;
        vi stk;
        stk.pb(start);
        vis[start] = 1;
        while (!stk.empty()) {
            int u = stk.back();
            if (outdeg[u] == 0) return u;
            bool pushed = false;
            while (dagPtr[u] < sz(dag[u])) {
                int v = dag[u][dagPtr[u]++];
                if (!vis[v]) {
                    vis[v] = 1;
                    stk.pb(v);
                    pushed = true;
                    break;
                }
            }
            if (!pushed) stk.pop_back();
        }
        return -1;
    };

    vector<pair<int, int>> matched;
    vi unmatchedSrc, unmatchedSnk;
    vi sinkMatched(sccCnt, 0);

    rep(c, 0, sccCnt) {
        if (indeg[c] == 0) {
            int t = findSink(c);
            if (t != -1) {
                matched.pb({c, t});
                sinkMatched[t] = 1;
            } else {
                unmatchedSrc.pb(c);
            }
        }
    }
    rep(c, 0, sccCnt) {
        if (outdeg[c] == 0 && !sinkMatched[c]) {
            unmatchedSnk.pb(c);
        }
    }

    vector<pair<int, int>> added;
    int p = sz(matched);
    rep(i, 0, p) {
        added.pb({matched[i].second, matched[(i + 1) % p].first});
    }

    int a = sz(unmatchedSrc);
    int b = sz(unmatchedSnk);
    int q = min(a, b);
    rep(i, 0, q) {
        added.pb({unmatchedSnk[i], unmatchedSrc[i]});
    }
    rep(i, q, a) {
        added.pb({matched[0].second, unmatchedSrc[i]});
    }
    rep(i, q, b) {
        added.pb({unmatchedSnk[i], matched[0].first});
    }

    cout << sz(added) << '\n';
    for (auto [u, v] : added) {
        cout << repNode[u] << ' ' << repNode[v] << '\n';
    }
    return 0;
}
