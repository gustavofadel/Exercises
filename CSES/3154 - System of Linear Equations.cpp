#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const ll MOD = 1e9 + 7;

ll modPow(ll a, ll e) {
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<vll> a(n, vll(m + 1));
    rep(i, 0, n) {
        rep(j, 0, m + 1) cin >> a[i][j];
    }

    vi where(m, -1);
    int row = 0;

    rep(col, 0, m) {
        if (row == n) break;
        int pivot = -1;
        rep(i, row, n) {
            if (a[i][col] != 0) {
                pivot = i;
                break;
            }
        }
        if (pivot == -1) continue;

        swap(a[row], a[pivot]);
        where[col] = row;

        ll invPivot = modPow(a[row][col], MOD - 2);
        rep(j, col, m + 1) a[row][j] = a[row][j] * invPivot % MOD;

        rep(i, 0, n) {
            if (i != row && a[i][col] != 0) {
                ll factor = a[i][col];
                rep(j, col, m + 1) {
                    a[i][j] = (a[i][j] - factor * a[row][j]) % MOD;
                    if (a[i][j] < 0) a[i][j] += MOD;
                }
            }
        }
        row++;
    }

    rep(i, row, n) {
        if (a[i][m] != 0) {
            cout << -1 << '\n';
            return 0;
        }
    }

    vll x(m, 0);
    rep(col, 0, m) {
        if (where[col] != -1) x[col] = a[where[col]][m];
    }

    rep(i, 0, m) cout << x[i] << (i + 1 == m ? '\n' : ' ');
    return 0;
}