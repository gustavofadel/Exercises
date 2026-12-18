#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

constexpr int MOD = 1000000007;

int main() {
    fastio;
    string s;
    int k;
    cin >> s >> k;

    vector<array<int, 26>> nxt(1);
    nxt[0].fill(-1);
    vector<uint8_t> isEnd(1, 0);

    rep(i, 0, k) {
        string w;
        cin >> w;
        int u = 0;
        for (char ch : w) {
            int c = ch - 'a';
            if (nxt[u][c] == -1) {
                nxt[u][c] = sz(nxt);
                array<int, 26> node;
                node.fill(-1);
                nxt.pb(node);
                isEnd.pb(0);
            }
            u = nxt[u][c];
        }
        isEnd[u] = 1;
    }

    int n = sz(s);
    vi dp(n + 1, 0);
    dp[n] = 1;

    per(i, n - 1, 0) {
        int u = 0;
        ll ways = 0;
        rep(j, i, n) {
            u = nxt[u][s[j] - 'a'];
            if (u == -1) break;
            if (isEnd[u]) {
                ways += dp[j + 1];
                if (ways >= MOD) ways -= MOD;
            }
        }
        dp[i] = int(ways);
    }

    cout << dp[0] << '\n';
    return 0;
}
