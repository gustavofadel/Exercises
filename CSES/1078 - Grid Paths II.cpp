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

static constexpr ll MOD = 1000000007;

static ll modPow(ll a, ll e) {
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> traps(m);
    rep(i, 0, m) {
        cin >> traps[i].first >> traps[i].second;
    }
    sort(all(traps));
    traps.pb({n, n});

    int maxVal = 2 * n;
    vll fact(maxVal + 1), invFact(maxVal + 1);
    fact[0] = 1;
    rep(i, 1, maxVal + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[maxVal] = modPow(fact[maxVal], MOD - 2);
    per(i, maxVal, 1) invFact[i - 1] = invFact[i] * i % MOD;

    auto ways = [&](int y1, int x1, int y2, int x2) -> ll {
        int dy = y2 - y1;
        int dx = x2 - x1;
        return fact[dy + dx] * invFact[dy] % MOD * invFact[dx] % MOD;
    };

    vll dp(m + 1, 0);
    rep(i, 0, m + 1) {
        ll cur = ways(1, 1, traps[i].first, traps[i].second);
        rep(j, 0, i) {
            if (traps[j].first <= traps[i].first && traps[j].second <= traps[i].second) {
                cur = (cur - dp[j] * ways(traps[j].first, traps[j].second, traps[i].first, traps[i].second)) % MOD;
                if (cur < 0) cur += MOD;
            }
        }
        dp[i] = cur;
    }

    cout << dp[m] << '\n';
    return 0;
}
