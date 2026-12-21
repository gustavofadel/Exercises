#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;
    int basis[30] = {};
    rep(i, 0, n) {
        int x;
        cin >> x;
        per(b, 29, 0) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                break;
            }
            x ^= basis[b];
        }
    }
    per(b, 29, 0) {
        if (!basis[b]) continue;
        per(j, b - 1, 0) {
            if (basis[j] && ((basis[b] >> j) & 1)) {
                basis[b] ^= basis[j];
            }
        }
    }
    vi vec;
    rep(b, 0, 30) {
        if (basis[b]) vec.pb(basis[b]);
    }
    int rank = sz(vec);
    int freeVars = n - rank;
    int mult = (freeVars >= 20) ? k : (1 << freeVars);
    int printed = 0;
    for (int idx = 0; printed < k; ++idx) {
        int val = 0;
        for (int b = 0; b < rank && (1 << b) <= idx; ++b) {
            if ((idx >> b) & 1) val ^= vec[b];
        }
        int take = min(mult, k - printed);
        rep(t, 0, take) {
            if (printed > 0) cout << ' ';
            cout << val;
            ++printed;
        }
    }
    cout << '\n';
    return 0;
}
