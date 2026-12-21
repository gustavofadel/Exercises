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

int main() {
    fastio;
    int n;
    cin >> n;
    vll pref(n + 1, 0);
    rep(i, 1, n + 1) {
        ll x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }

    vi hull;
    hull.reserve(n + 1);
    hull.pb(0);

    auto bad = [&](int a, int b, int c) {
        __int128 lhs = (__int128)(pref[b] - pref[a]) * (c - b);
        __int128 rhs = (__int128)(pref[c] - pref[b]) * (b - a);
        return lhs >= rhs;
    };

    rep(i, 1, n + 1) {
        while (sz(hull) >= 2 && bad(hull[sz(hull) - 2], hull.back(), i)) {
            hull.pop_back();
        }
        if (i > 1) cout << ' ';
        cout << i - hull.back();
        hull.pb(i);
    }
    cout << '\n';
    return 0;
}
