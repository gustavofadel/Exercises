#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using i128 = __int128_t;

int main() {
    fastio;
    int n;
    cin >> n;

    vector<ll> x(n), y(n);
    rep(i, 0, n) cin >> x[i] >> y[i];

    i128 area2 = 0;
    ll boundary = 0;

    rep(i, 0, n) {
        int j = (i + 1) % n;
        area2 += i128(x[i]) * y[j] - i128(y[i]) * x[j];
        boundary += gcd(abs(x[j] - x[i]), abs(y[j] - y[i]));
    }

    if (area2 < 0) area2 = -area2;
    ll inside = ll((area2 - boundary + 2) / 2);

    cout << inside << ' ' << boundary << '\n';
    return 0;
}
