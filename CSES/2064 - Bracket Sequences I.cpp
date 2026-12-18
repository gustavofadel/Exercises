#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

const ll MOD = 1e9 + 7;

ll modPow(ll a, ll e) {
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

    if (n & 1) {
        cout << 0 << '\n';
        return 0;
    }

    int k = n / 2;
    vector<ll> fact(n + 1, 1);
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;

    ll den = fact[k] * fact[k + 1] % MOD;
    cout << fact[n] * modPow(den, MOD - 2) % MOD << '\n';
    return 0;
}