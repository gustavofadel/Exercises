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
        if (e & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    fastio;
    int n;
    cin >> n;

    ll cnt = 1, sum = 1, prod = 1, cntExp = 1;

    rep(i, 0, n) {
        ll x, k;
        cin >> x >> k;

        cnt = cnt * ((k + 1) % MOD) % MOD;

        ll num = (modPow(x, k + 1) - 1 + MOD) % MOD;
        ll den = modPow(x - 1, MOD - 2);
        sum = sum * (num * den % MOD) % MOD;

        ll tri = (k * (k + 1) / 2) % (MOD - 1);
        ll term = modPow(x, tri * cntExp % (MOD - 1));
        prod = modPow(prod, k + 1) * term % MOD;

        cntExp = cntExp * ((k + 1) % (MOD - 1)) % (MOD - 1);
    }

    cout << cnt << ' ' << sum << ' ' << prod << '\n';
    return 0;
}