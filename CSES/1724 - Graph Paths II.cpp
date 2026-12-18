#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;
using Mat = vector<vll>;

const ll INF = 4e18;

Mat mul(const Mat &a, const Mat &b, int n) {
    Mat res(n, vll(n, INF));
    rep(i, 0, n) {
        rep(k, 0, n) {
            if (a[i][k] == INF) continue;
            rep(j, 0, n) {
                if (b[k][j] == INF) continue;
                res[i][j] = min(res[i][j], a[i][k] + b[k][j]);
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

    Mat base(n, vll(n, INF)), res(n, vll(n, INF));
    rep(i, 0, n) res[i][i] = 0;

    rep(i, 0, m) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        base[a - 1][b - 1] = min(base[a - 1][b - 1], c);
    }

    while (k > 0) {
        if (k & 1) res = mul(res, base, n);
        base = mul(base, base, n);
        k >>= 1;
    }

    cout << (res[0][n - 1] == INF ? -1 : res[0][n - 1]) << '\n';
    return 0;
}