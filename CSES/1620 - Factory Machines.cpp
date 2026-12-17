#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    ll t;
    cin >> n >> t;

    vll k(n);
    rep(i, 0, n) cin >> k[i];

    ll lo = 0, hi = 1e18;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        ll produced = 0;
        for (ll x : k) {
            produced += mid / x;
            if (produced >= t) break;
        }
        if (produced >= t) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}