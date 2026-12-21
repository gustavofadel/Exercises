#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

void fwht(vll& a) {
    int n = sz(a);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            rep(j, 0, len) {
                ll u = a[i + j];
                ll v = a[i + j + len];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
}

int main() {
    fastio;
    int n;
    cin >> n;
    vi pref(n + 1, 0);
    int maxVal = 0;
    rep(i, 1, n + 1) {
        int x;
        cin >> x;
        pref[i] = pref[i - 1] ^ x;
        if (pref[i] > maxVal) maxVal = pref[i];
    }
    int m = 1;
    while (m <= maxVal) m <<= 1;
    vll f(m, 0);
    bool hasZero = false;
    rep(i, 0, n + 1) {
        if (f[pref[i]] > 0) hasZero = true;
        f[pref[i]] = 1;
    }
    fwht(f);
    rep(i, 0, m) f[i] *= f[i];
    fwht(f);
    vi ans;
    if (hasZero) ans.pb(0);
    rep(i, 1, m) {
        if (f[i] > 0) ans.pb(i);
    }
    cout << sz(ans) << '\n';
    rep(i, 0, sz(ans)) {
        if (i > 0) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
