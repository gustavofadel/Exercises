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
    int n;
    cin >> n;

    vll fact(n + 1), invFact(n + 1), pwN(n + 1);
    fact[0] = 1;
    pwN[0] = 1;
    rep(i, 1, n + 1) {
        fact[i] = fact[i - 1] * i % MOD;
        pwN[i] = pwN[i - 1] * n % MOD;
    }
    invFact[n] = modPow(fact[n], MOD - 2);
    per(i, n, 1) invFact[i - 1] = invFact[i] * i % MOD;

    vll st(n + 1, 0), ans(n + 1, 0);
    st[0] = 1;

    rep(m, 1, n + 1) {
        per(k, m, 1) {
            st[k] = (st[k - 1] + (ll)(m - 1) * st[k]) % MOD;
        }
        st[0] = 0;

        ll comb = fact[n] * invFact[m] % MOD * invFact[n - m] % MOD;
        ll forest = (m == n) ? 1 : (ll)m * pwN[n - m - 1] % MOD;
        ll weight = comb * forest % MOD;

        rep(k, 1, m + 1) {
            ans[k] = (ans[k] + st[k] * weight) % MOD;
        }
    }

    rep(k, 1, n + 1) {
        cout << ans[k] << '\n';
    }
    return 0;
}
