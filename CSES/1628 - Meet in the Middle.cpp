#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vll = vector<ll>;

vll genSums(const vll &a, ll limit) {
    vll sums = {0};
    sums.reserve(1 << sz(a));
    for (ll v : a) {
        int cur = sz(sums);
        rep(i, 0, cur) {
            ll ns = sums[i] + v;
            if (ns <= limit) sums.pb(ns);
        }
    }
    sort(all(sums));
    return sums;
}

int main() {
    fastio;
    int n;
    ll x;
    cin >> n >> x;

    int mid = n / 2;
    vll leftArr(mid), rightArr(n - mid);
    rep(i, 0, mid) cin >> leftArr[i];
    rep(i, 0, n - mid) cin >> rightArr[i];

    vll leftSums = genSums(leftArr, x);
    vll rightSums = genSums(rightArr, x);

    ll ans = 0;
    int i = 0, j = sz(rightSums) - 1;
    while (i < sz(leftSums) && j >= 0) {
        ll s = leftSums[i] + rightSums[j];
        if (s < x) {
            ++i;
        } else if (s > x) {
            --j;
        } else {
            ll lv = leftSums[i], rv = rightSums[j];
            ll ci = 0, cj = 0;
            while (i < sz(leftSums) && leftSums[i] == lv) {
                ++i;
                ++ci;
            }
            while (j >= 0 && rightSums[j] == rv) {
                --j;
                ++cj;
            }
            ans += ci * cj;
        }
    }

    cout << ans << '\n';
    return 0;
}
