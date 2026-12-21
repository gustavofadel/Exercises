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

__int128 countOnes(ll x) {
    __int128 total = 0;
    __int128 p = 1;
    __int128 X = x;
    while (p <= X) {
        __int128 high = X / (p * 10);
        __int128 cur = (X / p) % 10;
        __int128 low = X % p;
        if (cur == 0) total += high * p;
        else if (cur == 1) total += high * p + low + 1;
        else total += (high + 1) * p;
        p *= 10;
    }
    return total;
}

int main() {
    fastio;
    ll n;
    cin >> n;
    ll lo = 1, hi = 1000000000000000000LL;
    ll ans = 1;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
        if (countOnes(mid) <= (__int128)n) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    cout << ans << '\n';
    return 0;
}
