#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Frame {
    int u, idx;
};

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    int V = n * m;
    int N = 2 * V;
    vector<array<uint8_t, 2>> col(V);
    rep(r, 0, n) {
        string s;
        cin >> s;
        rep(c, 0, m) {
            int f = s[c] - 'A';
            int id = r * m + c;
            col[id][0] = (uint8_t)((f + 1) % 3);
            col[id][1] = (uint8_t)((f + 2) % 3);
        }
    }

    vi adj(4 * N);
    vector<uint8_t> deg(N, 0);
    auto addEdge = [&](int u, int v) {
        adj[4 * u + deg[u]++] = v;
    };

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    rep(r, 0, n) {
        rep(c, 0, m) {
            int u = r * m + c;
            rep(d, 0, 4) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                int v = nr * m + nc;
                rep(a, 0, 2) {
                    if (col[v][0] == col[u][a]) {
                        addEdge(2 * u + a, 2 * v + 1);
                    } else if (col[v][1] == col[u][a]) {
                        addEdge(2 * u + a, 2 * v);
                    }
                }
            }
        }
    }

    vi tin(N, -1), low(N, 0), comp(N, -1);
    vector<uint8_t> onStk(N, 0);
    vi tarjanStk;
    tarjanStk.reserve(N);
    vector<Frame> dfsStk;
    dfsStk.reserve(N);
    int timer = 0, sccCnt = 0;

    rep(start, 0, N) {
        if (tin[start] != -1) continue;
        tin[start] = low[start] = timer++;
        tarjanStk.pb(start);
        onStk[start] = 1;
        dfsStk.pb({start, 0});
        while (!dfsStk.empty()) {
            int u = dfsStk.back().u;
            int &idx = dfsStk.back().idx;
            if (idx < deg[u]) {
                int v = adj[4 * u + idx++];
                if (tin[v] == -1) {
                    tin[v] = low[v] = timer++;
                    tarjanStk.pb(v);
                    onStk[v] = 1;
                    dfsStk.pb({v, 0});
                } else if (onStk[v]) {
                    low[u] = min(low[u], tin[v]);
                }
            } else {
                if (low[u] == tin[u]) {
                    while (true) {
                        int w = tarjanStk.back();
                        tarjanStk.pop_back();
                        onStk[w] = 0;
                        comp[w] = sccCnt;
                        if (w == u) break;
                    }
                    ++sccCnt;
                }
                dfsStk.pop_back();
                if (!dfsStk.empty()) {
                    int p = dfsStk.back().u;
                    low[p] = min(low[p], low[u]);
                }
            }
        }
    }

    rep(i, 0, V) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    string line(m, 'A');
    rep(r, 0, n) {
        rep(c, 0, m) {
            int id = r * m + c;
            int pick = (comp[2 * id + 1] < comp[2 * id]) ? 1 : 0;
            line[c] = (char)('A' + col[id][pick]);
        }
        cout << line << '\n';
    }
    return 0;
}
