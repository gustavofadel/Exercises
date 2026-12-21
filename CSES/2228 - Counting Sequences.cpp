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
    int n, k;
    cin >> n >> k;

    vi pw(k + 1, 0);
    vector<uint8_t> comp(k + 1, 0);
    vi primes;
    primes.reserve(k / 10 + 16);
    pw[1] = 1;

    rep(i, 2, k + 1) {
        if (!comp[i]) {
            primes.pb(i);
            pw[i] = (int)modPow(i, n);
        }
        for (int p : primes) {
            if ((ll)i * p > k) break;
            comp[i * p] = 1;
            pw[i * p] = (int)((ll)pw[i] * pw[p] % MOD);
            if (i % p == 0) break;
        }
    }

    vll fact(k + 1), invFact(k + 1);
    fact[0] = 1;
    rep(i, 1, k + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[k] = modPow(fact[k], MOD - 2);
    per(i, k, 1) invFact[i - 1] = invFact[i] * i % MOD;

    ll ans = 0;
    rep(i, 0, k + 1) {
        ll comb = fact[k] * invFact[i] % MOD * invFact[k - i] % MOD;
        ll term = comb * pw[k - i] % MOD;
        if (i & 1) {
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
