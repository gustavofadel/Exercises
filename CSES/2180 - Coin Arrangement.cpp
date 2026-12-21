#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    cin >> n;
    vll a(n), b(n);
    rep(i, 0, n) cin >> a[i];
    rep(i, 0, n) cin >> b[i];

    ll top = 0, bot = 0, ans = 0;
    rep(i, 0, n) {
        top += a[i] - 1;
        bot += b[i] - 1;
        if (top > 0 && bot < 0) {
            ll t = min(top, -bot);
            top -= t;
            bot += t;
            ans += t;
        } else if (top < 0 && bot > 0) {
            ll t = min(-top, bot);
            top += t;
            bot -= t;
            ans += t;
        }
        ans += llabs(top) + llabs(bot);
    }
    cout << ans << '\n';
    return 0;
}
