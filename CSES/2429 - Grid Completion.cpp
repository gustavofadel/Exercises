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

    vector<uint8_t> rowA(n, 0), rowB(n, 0), colA(n, 0), colB(n, 0);
    vector<pair<int, int>> posA, posB;

    rep(r, 0, n) {
        string row;
        cin >> row;
        rep(c, 0, n) {
            if (row[c] == 'A') {
                rowA[r] = 1;
                colA[c] = 1;
                posA.pb({r, c});
            } else if (row[c] == 'B') {
                rowB[r] = 1;
                colB[c] = 1;
                posB.pb({r, c});
            }
        }
    }

    int nA = n - sz(posA);
    int nB = n - sz(posB);
    int r0 = 0, c0 = 0;
    rep(i, 0, n) {
        if (!rowA[i] && !rowB[i]) r0++;
        if (!colA[i] && !colB[i]) c0++;
    }

    int pA = 0, pB = 0;
    for (const auto &p : posA) {
        if (!rowB[p.first] && !colB[p.second]) pA++;
    }
    for (const auto &p : posB) {
        if (!rowA[p.first] && !colA[p.second]) pB++;
    }

    vll fact(n + 1), invFact(n + 1);
    fact[0] = 1;
    rep(i, 1, n + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[n] = modPow(fact[n], MOD - 2);
    per(i, n, 1) invFact[i - 1] = invFact[i] * i % MOD;

    auto comb = [&](int a, int b) -> ll {
        if (b < 0 || b > a) return 0;
        return fact[a] * invFact[b] % MOD * invFact[a - b] % MOD;
    };

    ll ans = 0;
    int lim = min(r0, c0);
    rep(i, 0, lim + 1) {
        ll sA = 0;
        rep(k, 0, pB + 1) {
            ll term = comb(pB, k) * fact[nA - i - k] % MOD;
            if (k & 1) {
                sA -= term;
                if (sA < 0) sA += MOD;
            } else {
                sA += term;
                if (sA >= MOD) sA -= MOD;
            }
        }

        ll sB = 0;
        rep(j, 0, pA + 1) {
            ll term = comb(pA, j) * fact[nB - i - j] % MOD;
            if (j & 1) {
                sB -= term;
                if (sB < 0) sB += MOD;
            } else {
                sB += term;
                if (sB >= MOD) sB -= MOD;
            }
        }

        ll ways = comb(r0, i) * comb(c0, i) % MOD * fact[i] % MOD * sA % MOD * sB % MOD;
        if (i & 1) {
            ans -= ways;
            if (ans < 0) ans += MOD;
        } else {
            ans += ways;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
