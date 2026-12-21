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

constexpr int MOD = 1000000007;

int main() {
    fastio;
    int n, a;
    cin >> n >> a;
    vi pos, neg;
    int sumPos = 0, sumNeg = 0, cntZero = 0;
    rep(i, 0, n) {
        int x;
        cin >> x;
        int d = x - a;
        if (d > 0) {
            pos.pb(d);
            sumPos += d;
        } else if (d < 0) {
            neg.pb(-d);
            sumNeg += -d;
        } else {
            ++cntZero;
        }
    }

    int limit = min(sumPos, sumNeg);
    auto buildDP = [&](const vi& vals) {
        vi dp(limit + 1, 0);
        dp[0] = 1;
        int curMax = 0;
        for (int v : vals) {
            int nxtMax = min(limit, curMax + v);
            per(s, nxtMax, v) {
                dp[s] += dp[s - v];
                if (dp[s] >= MOD) dp[s] -= MOD;
            }
            curMax = nxtMax;
        }
        return dp;
    };

    vi dpPos = buildDP(pos);
    vi dpNeg = buildDP(neg);

    ll total = 0;
    rep(s, 0, limit + 1) {
        total = (total + (ll)dpPos[s] * dpNeg[s]) % MOD;
    }
    ll pow2 = 1;
    rep(i, 0, cntZero) {
        pow2 <<= 1;
        if (pow2 >= MOD) pow2 -= MOD;
    }
    ll ans = (total * pow2 - 1 + MOD) % MOD;
    cout << ans << '\n';
    return 0;
}
