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

    vi adjMask(n, 0);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adjMask[a] |= (1 << b);
        adjMask[b] |= (1 << a);
    }

    int full = 1 << n;
    vector<uint8_t> indep(full, 0);
    indep[0] = 1;
    rep(mask, 1, full) {
        int u = __builtin_ctz(mask);
        int prev = mask ^ (1 << u);
        if (indep[prev] && (prev & adjMask[u]) == 0) indep[mask] = 1;
    }

    vi dp(full, n + 1), choice(full, 0);
    dp[0] = 0;
    rep(mask, 1, full) {
        if (indep[mask]) {
            dp[mask] = 1;
            choice[mask] = mask;
            continue;
        }
        int u = __builtin_ctz(mask);
        int rest = mask ^ (1 << u);
        int cand = rest & ~adjMask[u];
        int best = n + 1;
        int bestSub = 1 << u;
        for (int sub = cand; ; sub = (sub - 1) & cand) {
            if (indep[sub]) {
                int val = dp[rest ^ sub] + 1;
                if (val < best) {
                    best = val;
                    bestSub = sub | (1 << u);
                }
            }
            if (sub == 0) break;
        }
        dp[mask] = best;
        choice[mask] = bestSub;
    }

    vi color(n, 0);
    int cur = full - 1;
    int col = 0;
    while (cur > 0) {
        ++col;
        int take = choice[cur];
        for (int x = take; x > 0; x &= x - 1) {
            color[__builtin_ctz(x)] = col;
        }
        cur ^= take;
    }

    cout << dp[full - 1] << '\n';
    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << color[i];
    }
    cout << '\n';
    return 0;
}
