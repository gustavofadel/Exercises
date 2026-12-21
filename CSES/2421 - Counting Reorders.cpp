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
    string s;
    cin >> s;
    int n = sz(s);

    vi cnt(26, 0);
    for (char ch : s) {
        cnt[ch - 'a']++;
    }

    vll fact(n + 1), invFact(n + 1);
    fact[0] = 1;
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[n] = modPow(fact[n], MOD - 2);
    per(i, n, 1) invFact[i - 1] = invFact[i] * i % MOD;

    auto comb = [&](int a, int b) -> ll {
        return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
    };

    vll dp = {1};
    int curSum = 0;

    rep(ch, 0, 26) {
        int c = cnt[ch];
        if (c == 0) continue;

        vll poly(c + 1, 0);
        rep(j, 1, c + 1) {
            poly[j] = comb(c - 1, j - 1) * invFact[j] % MOD;
        }

        vll ndp(curSum + c + 1, 0);
        rep(a, 0, curSum + 1) {
            if (dp[a] == 0) continue;
            ll base = dp[a];
            rep(j, 1, c + 1) {
                ndp[a + j] = (ndp[a + j] + base * poly[j]) % MOD;
            }
        }

        curSum += c;
        dp.swap(ndp);
    }

    ll ans = 0;
    rep(j, 1, n + 1) {
        ll term = dp[j] * fact[j] % MOD;
        if ((n - j) & 1) {
            ans -= term;
            if (ans < 0) ans += MOD;
        } else {
            ans += term;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
