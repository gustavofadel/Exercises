#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;

int main() {
    fastio;
    ll n;
    cin >> n;
    ll m = n + 1;
    ll ans = 0;
    for (ll bit = 1; bit <= n; bit <<= 1) {
        ll period = bit << 1;
        ans += (m / period) * bit;
        ll rem = m % period;
        if (rem > bit) ans += rem - bit;
    }
    cout << ans << '\n';
    return 0;
}
