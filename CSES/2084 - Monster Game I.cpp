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
    int n;
    ll x;
    cin >> n >> x;

    vll s(n), f(n);
    rep(i, 0, n) cin >> s[i];
    rep(i, 0, n) cin >> f[i];

    deque<Line> dq;
    dq.push_back({x, 0});

    ll ans = 0;
    rep(i, 0, n) {
        while (sz(dq) >= 2 && dq[0].eval(s[i]) >= dq[1].eval(s[i])) {
            dq.pop_front();
        }
        ll cur = dq.front().eval(s[i]);
        ans = cur;

        Line nw = {f[i], cur};
        if (!dq.empty() && dq.back().m == nw.m) {
            if (nw.b >= dq.back().b) continue;
            dq.pop_back();
        }
        while (sz(dq) >= 2 && bad(dq[sz(dq) - 2], dq.back(), nw)) {
            dq.pop_back();
        }
        dq.push_back(nw);
    }

    cout << ans << '\n';
    return 0;
}
