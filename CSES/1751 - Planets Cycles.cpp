#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    vi nxt(n + 1);
    rep(i, 1, n + 1) cin >> nxt[i];

    vi state(n + 1, 0), ans(n + 1, 0);

    rep(i, 1, n + 1) {
        if (state[i] != 0) continue;

        vi path;
        int cur = i;
        while (state[cur] == 0) {
            state[cur] = 1;
            path.pb(cur);
            cur = nxt[cur];
        }

        if (state[cur] == 1) {
            int idx = 0;
            while (path[idx] != cur) idx++;
            int cycleLen = sz(path) - idx;
            rep(j, idx, sz(path)) ans[path[j]] = cycleLen;
            for (int j = idx - 1; j >= 0; --j) {
                ans[path[j]] = cycleLen + (idx - j);
            }
        } else {
            int base = ans[cur];
            for (int j = sz(path) - 1; j >= 0; --j) {
                ans[path[j]] = base + (sz(path) - j);
            }
        }

        for (int u : path) state[u] = 2;
    }

    rep(i, 1, n + 1) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}