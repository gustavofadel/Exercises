#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

vector<vi> adj;
vi state, parent;
int cycleStart = -1, cycleEnd = -1;

bool dfs(int u) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 0) {
            parent[v] = u;
            if (dfs(v)) return true;
        } else if (state[v] == 1) {
            cycleStart = v;
            cycleEnd = u;
            return true;
        }
    }
    state[u] = 2;
    return false;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vi());
    state.assign(n + 1, 0);
    parent.assign(n + 1, 0);

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
    }

    rep(i, 1, n + 1) {
        if (state[i] == 0 && dfs(i)) break;
    }

    if (cycleStart == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vi cycle;
    cycle.pb(cycleStart);
    for (int cur = cycleEnd; cur != cycleStart; cur = parent[cur]) {
        cycle.pb(cur);
    }
    cycle.pb(cycleStart);
    reverse(all(cycle));

    cout << sz(cycle) << '\n';
    rep(i, 0, sz(cycle)) cout << cycle[i] << (i + 1 == sz(cycle) ? '\n' : ' ');
    return 0;
}