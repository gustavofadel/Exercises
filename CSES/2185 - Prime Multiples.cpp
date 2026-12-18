#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

int main() {
    fastio;
    ll n;
    int k;
    cin >> n >> k;

    vll a(k);
    rep(i, 0, k) cin >> a[i];

    ll ans = 0;
    int totalMasks = 1 << k;

    rep(mask, 1, totalMasks) {
        ll prod = 1;
        bool overflow = false;
        rep(i, 0, k) {
            if (mask & (1 << i)) {
                if (prod > n / a[i]) {
                    overflow = true;
                    break;
                }
                prod *= a[i];
            }
        }
        if (overflow) continue;
        if (__builtin_popcount(mask) & 1) ans += n / prod;
        else ans -= n / prod;
    }

    cout << ans << '\n';
    return 0;
}