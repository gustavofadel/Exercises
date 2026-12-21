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

static constexpr int MAXN = 5000;
static constexpr ll MOD = 1000000007;

static int derExc[MAXN + 1][MAXN + 1];
static ll fact[MAXN + 1];
static ll invFact[MAXN + 1];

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
    fact[0] = 1;
    rep(i, 1, MAXN + 1) fact[i] = fact[i - 1] * i % MOD;
    invFact[MAXN] = modPow(fact[MAXN], MOD - 2);
    per(i, MAXN, 1) invFact[i - 1] = invFact[i] * i % MOD;

    derExc[0][0] = 1;
    rep(m, 2, MAXN + 1) {
        rep(b, 1, m) {
            ll val = (ll)b * derExc[m - 1][b]
                   + (ll)(m - b) * derExc[m - 1][b - 1]
                   + (ll)(m - 1) * derExc[m - 2][b - 1];
            derExc[m][b] = (int)(val % MOD);
        }
    }

    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        if (a + b > n) {
            cout << 0 << '\n';
            continue;
        }
        int m = a + b;
        int d = n - m;
        ll comb = fact[n] * invFact[d] % MOD * invFact[m] % MOD;
        ll ans = fact[n] * comb % MOD * derExc[m][b] % MOD;
        cout << ans << '\n';
    }
    return 0;
}
