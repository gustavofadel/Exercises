#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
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
    string s;
    cin >> s;
    int n = sz(s);

    vector<ll> fact(n + 1, 1);
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;

    int cnt[26] = {0};
    for (char c : s) cnt[c - 'a']++;

    ll den = 1;
    rep(i, 0, 26) den = den * fact[cnt[i]] % MOD;

    cout << fact[n] * modPow(den, MOD - 2) % MOD << '\n';
    return 0;
}