#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

int main() {
    fastio;
    int n;
    cin >> n;

    ll minSum = LLONG_MAX, maxSum = LLONG_MIN;
    ll minDiff = LLONG_MAX, maxDiff = LLONG_MIN;

    rep(i, 0, n) {
        ll x, y;
        cin >> x >> y;
        ll s = x + y;
        ll d = x - y;
        minSum = min(minSum, s);
        maxSum = max(maxSum, s);
        minDiff = min(minDiff, d);
        maxDiff = max(maxDiff, d);
        cout << max(maxSum - minSum, maxDiff - minDiff) << '\n';
    }

    return 0;
}
