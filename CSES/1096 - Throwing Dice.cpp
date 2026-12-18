#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

const ll MOD = 1e9 + 7;

struct Mat {
    ll a[6][6] = {};
};

Mat mul(const Mat &x, const Mat &y) {
    Mat res;
    rep(i, 0, 6) {
        rep(k, 0, 6) {
            if (!x.a[i][k]) continue;
            rep(j, 0, 6) {
                res.a[i][j] = (res.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
            }
        }
    }
    return res;
}

int main() {
    fastio;
    ll n;
    cin >> n;

    Mat base, res;
    rep(i, 0, 6) {
        base.a[0][i] = 1;
        res.a[i][i] = 1;
    }
    rep(i, 1, 6) base.a[i][i - 1] = 1;

    while (n > 0) {
        if (n & 1) res = mul(res, base);
        base = mul(base, base);
        n >>= 1;
    }

    cout << res.a[0][0] << '\n';
    return 0;
}