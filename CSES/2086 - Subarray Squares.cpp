#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
using vll = vector<ll>;
using i128 = __int128_t;

struct Line {
    ll m, b;
    inline ll eval(ll x) const { return m * x + b; }
};

inline bool bad(const Line &l1, const Line &l2, const Line &l3) {
    return i128(l3.b - l1.b) * (l1.m - l2.m) <= i128(l2.b - l1.b) * (l1.m - l3.m);
}

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vll pref(n + 1, 0);
    rep(i, 1, n + 1) {
        ll x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }

    vll dp(n + 1, 0), ndp(n + 1, 0);
    rep(i, 1, n + 1) dp[i] = pref[i] * pref[i];

    vector<Line> hull(n + 1);
    rep(part, 2, k + 1) {
        int head = 0, tail = 0;
        auto add = [&](Line nw) {
            while (tail - head >= 2 && bad(hull[tail - 2], hull[tail - 1], nw)) {
                --tail;
            }
            hull[tail++] = nw;
        };
        int j0 = part - 1;
        add({-2 * pref[j0], dp[j0] + pref[j0] * pref[j0]});

        rep(i, part, n + 1) {
            ll x = pref[i];
            while (tail - head >= 2 && hull[head].eval(x) >= hull[head + 1].eval(x)) {
                ++head;
            }
            ndp[i] = x * x + hull[head].eval(x);
            add({-2 * x, dp[i] + x * x});
        }
        dp.swap(ndp);
    }

    cout << dp[n] << '\n';
    return 0;
}
