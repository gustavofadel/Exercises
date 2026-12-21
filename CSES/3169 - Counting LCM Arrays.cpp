#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const ll MOD = 1000000007;

struct Mat {
    ll m[2][2];
};

Mat mul(const Mat& a, const Mat& b) {
    Mat c = {{{0, 0}, {0, 0}}};
    rep(i, 0, 2) rep(k, 0, 2) if (a.m[i][k]) {
        rep(j, 0, 2) {
            c.m[i][j] = (c.m[i][j] + a.m[i][k] * b.m[k][j]) % MOD;
        }
    }
    return c;
}

ll solve_exp(ll n, int e) {
    Mat res = {{{1, 0}, {0, 1}}};
    Mat base = {{{1, 1}, {e % MOD, 0}}};
    ll p = n - 1;
    while (p > 0) {
        if (p & 1) res = mul(res, base);
        base = mul(base, base);
        p >>= 1;
    }
    ll s0 = (res.m[0][0] + res.m[0][1] * e) % MOD;
    ll s1 = (res.m[1][0] + res.m[1][1] * e) % MOD;
    return (s0 + s1) % MOD;
}

int main() {
    fastio;
    const int LIM = 31623;
    vector<bool> is_comp(LIM + 1, false);
    vi primes;
    rep(i, 2, LIM + 1) {
        if (!is_comp[i]) {
            primes.pb(i);
            if (1LL * i * i <= LIM) {
                for (int j = i * i; j <= LIM; j += i) is_comp[j] = true;
            }
        }
    }

    int t;
    cin >> t;
    while (t--) {
        ll n;
        int k;
        cin >> n >> k;
        ll ans = 1;
        int rem = k;
        for (int p : primes) {
            if (1LL * p * p > rem) break;
            if (rem % p == 0) {
                int e = 0;
                while (rem % p == 0) {
                    rem /= p;
                    ++e;
                }
                ans = ans * solve_exp(n, e) % MOD;
            }
        }
        if (rem > 1) {
            ans = ans * solve_exp(n, 1) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
