#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;

const ll MOD = 1e9 + 7;

ll modPow(ll a, ll e) {
    ll res = 1;
    a %= MOD;
    e %= (MOD - 1);
    while (e > 0) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    fastio;
    ll n;
    cin >> n;

    ll sq = n * n;
    ll c0 = sq;
    ll c180 = (sq + 1) / 2;
    ll c90 = (n & 1) ? (sq + 3) / 4 : sq / 4;

    ll ans = (modPow(2, c0) + modPow(2, c180) + 2 * modPow(2, c90)) % MOD;
    ans = ans * modPow(4, MOD - 2) % MOD;

    cout << ans << '\n';
    return 0;
}