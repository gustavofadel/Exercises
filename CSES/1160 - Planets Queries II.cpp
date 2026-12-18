#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

const int MAXN = 200005;
const int LOG = 19;

int up[LOG][MAXN];

int jump(int u, int k) {
    rep(b, 0, LOG) {
        if (k & (1 << b)) u = up[b][u];
    }
    return u;
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(i, 1, n + 1) cin >> up[0][i];

    rep(b, 1, LOG) {
        rep(i, 1, n + 1) {
            up[b][i] = up[b - 1][up[b - 1][i]];
        }
    }

    vi state(n + 1, 0), cycleId(n + 1, -1), distToCycle(n + 1, 0), cyclePos(n + 1, -1);
    vi cycleLen;

    rep(i, 1, n + 1) {
        if (state[i] != 0) continue;

        vi path;
        int cur = i;
        while (state[cur] == 0) {
            state[cur] = 1;
            path.pb(cur);
            cur = up[0][cur];
        }

        if (state[cur] == 1) {
            int idx = 0;
            while (path[idx] != cur) idx++;
            int cid = sz(cycleLen);
            int len = sz(path) - idx;
            cycleLen.pb(len);

            rep(j, idx, sz(path)) {
                int u = path[j];
                cycleId[u] = cid;
                distToCycle[u] = 0;
                cyclePos[u] = j - idx;
            }
            for (int j = idx - 1; j >= 0; --j) {
                int u = path[j];
                cycleId[u] = cid;
                distToCycle[u] = idx - j;
            }
        } else {
            int cid = cycleId[cur];
            int baseDist = distToCycle[cur];
            for (int j = sz(path) - 1; j >= 0; --j) {
                int u = path[j];
                cycleId[u] = cid;
                distToCycle[u] = baseDist + (sz(path) - j);
            }
        }

        for (int u : path) state[u] = 2;
    }

    while (q--) {
        int a, b;
        cin >> a >> b;

        if (cycleId[a] != cycleId[b]) {
            cout << -1 << '\n';
        } else if (distToCycle[b] == 0) {
            int d = distToCycle[a];
            int entry = jump(a, d);
            int len = cycleLen[cycleId[a]];
            int diff = (cyclePos[b] - cyclePos[entry] + len) % len;
            cout << d + diff << '\n';
        } else {
            int diff = distToCycle[a] - distToCycle[b];
            if (diff >= 0 && jump(a, diff) == b) cout << diff << '\n';
            else cout << -1 << '\n';
        }
    }

    return 0;
}