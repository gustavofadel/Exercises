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

int main() {
    fastio;
    int n;
    cin >> n;
    vector<vi> adj(n);
    rep(i, 0, n) {
        string row;
        cin >> row;
        rep(j, 0, n) {
            if (row[j] == 'o') adj[i].pb(j);
        }
    }

    vi matchL(n, -1), matchR(n, -1);
    vi vis(n, 0);
    int tok = 0;

    auto dfs = [&](auto&& self, int u) -> bool {
        if (vis[u] == tok) return false;
        vis[u] = tok;
        for (int v : adj[u]) {
            if (matchR[v] == -1 || self(self, matchR[v])) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        return false;
    };

    rep(u, 0, n) {
        ++tok;
        dfs(dfs, u);
    }

    vector<uint8_t> visL(n, 0), visR(n, 0);
    auto alt = [&](auto&& self, int u) -> void {
        visL[u] = 1;
        for (int v : adj[u]) {
            if (!visR[v]) {
                visR[v] = 1;
                if (matchR[v] != -1 && !visL[matchR[v]]) {
                    self(self, matchR[v]);
                }
            }
        }
    };

    rep(u, 0, n) {
        if (matchL[u] == -1 && !visL[u]) {
            alt(alt, u);
        }
    }

    vector<pair<int, int>> ans;
    rep(u, 0, n) {
        if (!visL[u]) ans.pb({1, u + 1});
    }
    rep(v, 0, n) {
        if (visR[v]) ans.pb({2, v + 1});
    }

    cout << sz(ans) << '\n';
    for (auto [type, idx] : ans) {
        cout << type << ' ' << idx << '\n';
    }
    return 0;
}
