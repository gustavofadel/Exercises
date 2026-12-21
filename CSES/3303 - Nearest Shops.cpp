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

struct State {
    int node;
    int src;
    int dist;
};

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    vi dist1(n + 1, -1), src1(n + 1, -1);
    vi dist2(n + 1, -1), src2(n + 1, -1);
    queue<State> q;

    rep(i, 0, k) {
        int s;
        cin >> s;
        if (src1[s] == -1) {
            dist1[s] = 0;
            src1[s] = s;
            q.push({s, s, 0});
        }
    }

    vector<vi> adj(n + 1);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
        adj[b].pb(a);
    }

    while (!q.empty()) {
        State cur = q.front();
        q.pop();
        int nd = cur.dist + 1;
        for (int v : adj[cur.node]) {
            if (src1[v] == -1) {
                src1[v] = cur.src;
                dist1[v] = nd;
                q.push({v, cur.src, nd});
            } else if (src1[v] != cur.src && src2[v] == -1) {
                src2[v] = cur.src;
                dist2[v] = nd;
                q.push({v, cur.src, nd});
            }
        }
    }

    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        if (src1[i] != i) cout << dist1[i];
        else cout << dist2[i];
    }
    cout << '\n';
    return 0;
}
