#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    ll x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;

    vi suf(k);
    ll cur = x;
    int pref = 0;
    int ans = 0;

    rep(i, 0, k) {
        int v = int(cur);
        suf[i] = v;
        pref |= v;
        cur = (a * cur + b) % c;
    }
    ans ^= pref;

    per(j, k - 2, 0) suf[j] |= suf[j + 1];

    int idx = 0;
    pref = 0;
    rep(i, k, n) {
        int v = int(cur);
        cur = (a * cur + b) % c;
        pref = (idx == 0 ? v : (pref | v));
        int winOr = (idx == k - 1 ? pref : (suf[idx + 1] | pref));
        ans ^= winOr;
        suf[idx] = v;
        ++idx;
        if (idx == k) {
            per(j, k - 2, 0) suf[j] |= suf[j + 1];
            idx = 0;
        }
    }

    cout << ans << '\n';
    return 0;
}
