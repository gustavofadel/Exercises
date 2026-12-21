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

int main() {
    fastio;
    const int MAXV = 5000;
    vi spf(MAXV + 1, 0);
    vi small_id(MAXV + 1, -1);
    int small_cnt = 0;
    rep(i, 2, MAXV + 1) {
        if (spf[i] == 0) {
            if (i * i <= MAXV) small_id[i] = small_cnt++;
            for (int j = i; j <= MAXV; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }

    vi basis(small_cnt, 0);
    vi large_rep(MAXV + 1, 0);
    vector<bool> has_large(MAXV + 1, false);
    int rank = 0;

    auto insert_small = [&](int mask) {
        per(b, 0, small_cnt) {
            if (!(mask & (1 << b))) continue;
            if (!basis[b]) {
                basis[b] = mask;
                ++rank;
                return;
            }
            mask ^= basis[b];
        }
    };

    int n;
    cin >> n;
    rep(i, 0, n) {
        int x;
        cin >> x;
        int mask = 0;
        int large_p = 0;
        while (x > 1) {
            int p = spf[x];
            int parity = 0;
            while (x % p == 0) {
                x /= p;
                parity ^= 1;
            }
            if (parity) {
                if (small_id[p] != -1) mask ^= (1 << small_id[p]);
                else large_p = p;
            }
        }
        if (large_p != 0) {
            if (!has_large[large_p]) {
                has_large[large_p] = true;
                large_rep[large_p] = mask;
                ++rank;
            } else {
                insert_small(mask ^ large_rep[large_p]);
            }
        } else {
            insert_small(mask);
        }
    }

    ll ans = 1;
    ll base = 2;
    int exp = n - rank;
    while (exp > 0) {
        if (exp & 1) ans = ans * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    cout << ans << '\n';
    return 0;
}
