#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vll a(n);
    ll lo = 0, hi = 0;
    rep(i, 0, n) {
        cin >> a[i];
        lo = max(lo, a[i]);
        hi += a[i];
    }

    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        int parts = 1;
        ll cur = 0;
        for (ll x : a) {
            if (cur + x > mid) {
                parts++;
                cur = x;
            } else {
                cur += x;
            }
        }
        if (parts <= k) hi = mid;
        else lo = mid + 1;
    }

    cout << lo << '\n';
    return 0;
}