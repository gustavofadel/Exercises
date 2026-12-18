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
    int n, m;
    cin >> n >> m;

    int total = n + m - 1;
    vector<ll> fact(total + 1, 1);
    rep(i, 1, total + 1) fact[i] = fact[i - 1] * i % MOD;

    ll den = fact[m] * fact[n - 1] % MOD;
    cout << fact[total] * modPow(den, MOD - 2) % MOD << '\n';
    return 0;
}