#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;
using Mat = vector<vll>;

const ll MOD = 1e9 + 7;

Mat mul(const Mat &a, const Mat &b, int n) {
    Mat res(n, vll(n, 0));
    rep(i, 0, n) {
        rep(k, 0, n) {
            if (!a[i][k]) continue;
            rep(j, 0, n) {
                res[i][j] = (res[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }
    return res;
}

int main() {
    fastio;
    int n, m;
    ll k;
    cin >> n >> m >> k;

    Mat base(n, vll(n, 0)), res(n, vll(n, 0));
    rep(i, 0, n) res[i][i] = 1;

    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        base[a - 1][b - 1]++;
    }

    while (k > 0) {
        if (k & 1) res = mul(res, base, n);
        base = mul(base, base, n);
        k >>= 1;
    }

    cout << res[0][n - 1] << '\n';
    return 0;
}