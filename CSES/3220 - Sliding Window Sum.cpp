#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

int main() {
    fastio;
    int n, k;
    ll x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;

    ll curR = x, curL = x;
    ll winSum = 0, ans = 0;

    rep(i, 0, n) {
        winSum += curR;
        curR = (a * curR + b) % c;
        if (i >= k) {
            winSum -= curL;
            curL = (a * curL + b) % c;
        }
        if (i >= k - 1) ans ^= winSum;
    }

    cout << ans << '\n';
    return 0;
}
