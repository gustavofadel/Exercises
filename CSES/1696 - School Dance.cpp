#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

vector<vi> adj;
vi matchGirl;
vector<bool> vis;

bool dfs(int boy) {
    for (int girl : adj[boy]) {
        if (vis[girl]) continue;
        vis[girl] = true;
        if (matchGirl[girl] == 0 || dfs(matchGirl[girl])) {
            matchGirl[girl] = boy;
            return true;
        }
    }
    return false;
}

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    adj.assign(n + 1, vi());
    rep(i, 0, k) {
        int a, b;
        cin >> a >> b;
        adj[a].pb(b);
    }

    matchGirl.assign(m + 1, 0);
    int total = 0;

    rep(boy, 1, n + 1) {
        vis.assign(m + 1, false);
        if (dfs(boy)) total++;
    }

    cout << total << '\n';
    rep(girl, 1, m + 1) {
        if (matchGirl[girl] != 0) {
            cout << matchGirl[girl] << ' ' << girl << '\n';
        }
    }

    return 0;
}