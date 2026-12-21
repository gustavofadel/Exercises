#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

ll revOp(int l, int r) {
    cout << l << ' ' << r << endl;
    ll inv;
    cin >> inv;
    if (inv == 0) exit(0);
    return inv;
}

int main() {
    fastio;
    int n;
    cin >> n;

    ll inv0 = revOp(1, 1);
    vll prefInv(n + 1, 0);
    rep(k, 2, n + 1) {
        ll inv1 = revOp(1, k);
        ll pairs = 1LL * k * (k - 1) / 2;
        prefInv[k] = (pairs - (inv1 - inv0)) / 2;
        inv0 = revOp(1, k);
    }

    vi pool(n);
    iota(all(pool), 1);
    vi a(n + 1);
    per(k, n, 1) {
        int d = (int)(prefInv[k] - prefInv[k - 1]);
        int idx = k - 1 - d;
        a[k] = pool[idx];
        pool.erase(pool.begin() + idx);
    }

    rep(i, 1, n + 1) {
        int pos = i;
        while (a[pos] != i) ++pos;
        if (pos != i) {
            revOp(i, pos);
            reverse(a.begin() + i, a.begin() + pos + 1);
        }
    }
    return 0;
}
