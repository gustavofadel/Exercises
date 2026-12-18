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
    string pref;
    cin >> n >> pref;

    if (n & 1) {
        cout << 0 << '\n';
        return 0;
    }

    int openCnt = 0, closeCnt = 0;
    for (char c : pref) {
        if (c == '(') openCnt++;
        else closeCnt++;
        if (closeCnt > openCnt) {
            cout << 0 << '\n';
            return 0;
        }
    }

    int remOpen = n / 2 - openCnt;
    int remClose = n / 2 - closeCnt;
    if (remOpen < 0 || remClose < 0) {
        cout << 0 << '\n';
        return 0;
    }

    int total = remOpen + remClose;
    vector<ll> fact(total + 1, 1), invFact(total + 1, 1);
    rep(i, 1, total + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[total] = modPow(fact[total], MOD - 2);
    for (int i = total; i >= 1; --i) invFact[i - 1] = invFact[i] * i % MOD;

    auto nCr = [&](int N, int R) -> ll {
        if (R < 0 || R > N) return 0;
        return fact[N] * invFact[R] % MOD * invFact[N - R] % MOD;
    };

    ll ans = (nCr(total, remOpen) - nCr(total, remOpen - 1) + MOD) % MOD;
    cout << ans << '\n';
    return 0;
}