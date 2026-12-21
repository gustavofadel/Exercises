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

    int maxEdges = n * (n - 1) / 2;
    vll pw2(maxEdges + 1);
    pw2[0] = 1;
    rep(i, 1, maxEdges + 1) {
        pw2[i] = pw2[i - 1] * 2;
        if (pw2[i] >= MOD) pw2[i] -= MOD;
    }

    vll fact(n + 1), invFact(n + 1);
    fact[0] = 1;
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[n] = modPow(fact[n], MOD - 2);
    per(i, n, 1) invFact[i - 1] = invFact[i] * i % MOD;

    auto comb = [&](int a, int b) -> ll {
        return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
    };

    vll total(n + 1), strong(n + 1, 0);
    rep(m, 0, n + 1) {
        total[m] = pw2[m * (m - 1) / 2];
    }

    rep(m, 1, n + 1) {
        ll cur = total[m];
        rep(s, 1, m) {
            ll sub = comb(m, s) * strong[s] % MOD * total[m - s] % MOD;
            cur -= sub;
            if (cur < 0) cur += MOD;
        }
        strong[m] = cur;
    }

    vll egf(n + 1, 0);
    rep(m, 1, n + 1) {
        egf[m] = strong[m] * invFact[m] % MOD;
    }

    vll cur = egf;
    vll nxt(n + 1, 0);
    rep(k, 1, n + 1) {
        cout << cur[n] * fact[n] % MOD << '\n';
        if (k == n) break;
        fill(all(nxt), 0);
        rep(m, k, n) {
            if (cur[m] == 0) continue;
            ll base = cur[m];
            rep(s, 1, n - m + 1) {
                nxt[m + s] = (nxt[m + s] + base * egf[s]) % MOD;
            }
        }
        cur.swap(nxt);
    }

    return 0;
}
