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

static int16_t distArr[2501][5004];
static int bfsQ[5004];

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    vector<vi> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    int rowBytes = (2 * n + 2) * (int)sizeof(int16_t);
    rep(s, 1, n + 1) {
        int16_t *d = distArr[s];
        memset(d, -1, rowBytes);
        int head = 0, tail = 0;
        int startState = s << 1;
        d[startState] = 0;
        bfsQ[tail++] = startState;

        while (head < tail) {
            int cur = bfsQ[head++];
            int u = cur >> 1;
            int np = (cur & 1) ^ 1;
            int16_t nd = d[cur] + 1;
            for (int v : adj[u]) {
                int nxt = (v << 1) | np;
                if (d[nxt] == -1) {
                    d[nxt] = nd;
                    bfsQ[tail++] = nxt;
                }
            }
        }
    }

    rep(i, 0, q) {
        int a, b, x;
        cin >> a >> b >> x;
        if (x > 0 && adj[a].empty()) {
            cout << "NO\n";
            continue;
        }
        int16_t d = distArr[a][(b << 1) | (x & 1)];
        if (d != -1 && d <= x) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
