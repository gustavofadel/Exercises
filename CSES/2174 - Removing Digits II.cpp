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
    ll n;
    cin >> n;

    ll pow10[19];
    pow10[0] = 1;
    rep(i, 1, 19) pow10[i] = pow10[i - 1] * 10;

    pair<ll, int> jump[19][10][10];
    rep(mx, 1, 10) {
        rep(d, 0, 10) {
            int cur = d;
            ll st = 0;
            while (cur >= 0) {
                cur -= max(mx, cur);
                ++st;
            }
            jump[1][mx][d] = {st, 10 + cur};
        }
    }
    rep(k, 2, 19) {
        rep(mx, 1, 10) {
            rep(d, 0, 10) {
                ll st = 0;
                int curD = d;
                per(top, 0, 10) {
                    auto [add, nd] = jump[k - 1][max(mx, top)][curD];
                    st += add;
                    curD = nd;
                }
                jump[k][mx][d] = {st, curD};
            }
        }
    }

    ll ans = 0;
    while (n >= 10) {
        int k = 1;
        ll t = n / 10;
        while (t >= 10 && t % 10 == 9) {
            ++k;
            t /= 10;
        }
        int mx = 0;
        ll p = t;
        while (p > 0) {
            mx = max(mx, (int)(p % 10));
            p /= 10;
        }
        int d0 = (int)(n % 10);
        auto [st, nd] = jump[k][mx][d0];
        ans += st;
        n = t * pow10[k] - 10 + nd;
    }
    if (n > 0) ++ans;
    cout << ans << '\n';
    return 0;
}
