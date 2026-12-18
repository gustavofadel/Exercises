#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

const ll MOD = 1e9 + 7;

ll modPow(ll a, ll e) {
    ll res = 1;
    a %= MOD;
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
    ll m;
    cin >> n >> m;

    vector<ll> powM(n + 1, 1);
    rep(i, 1, n + 1) powM[i] = powM[i - 1] * m % MOD;

    ll ans = 0;
    rep(i, 0, n) {
        ans += powM[std::gcd(i, n)];
        if (ans >= MOD) ans -= MOD;
    }

    cout << ans * modPow(n, MOD - 2) % MOD << '\n';
    return 0;
}