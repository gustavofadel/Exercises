#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    ll k;
    cin >> n >> k;
    vll a(2 * n);
    ll total = 0;
    rep(i, 0, n) {
        cin >> a[i];
        a[i + n] = a[i];
        total += a[i];
    }

    if (total <= k) {
        cout << 1 << '\n';
        return 0;
    }

    int m = 2 * n;
    const int LOG = 18;
    vector<vi> up(LOG, vi(m + 1, m));
    int r = 0;
    ll curSum = 0;
    rep(l, 0, m) {
        while (r < m && curSum + a[r] <= k) {
            curSum += a[r];
            ++r;
        }
        up[0][l] = r;
        curSum -= a[l];
    }
    up[0][m] = m;

    rep(p, 1, LOG) {
        rep(i, 0, m + 1) {
            up[p][i] = up[p - 1][up[p - 1][i]];
        }
    }

    int ans = n;
    rep(i, 0, n) {
        int pos = i;
        int jumps = 0;
        per(p, LOG - 1, 0) {
            if (up[p][pos] < i + n) {
                pos = up[p][pos];
                jumps += (1 << p);
            }
        }
        ans = min(ans, jumps + 1);
    }

    cout << ans << '\n';
    return 0;
}
