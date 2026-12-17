#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

void solve() {
    int n, a, b;
    cin >> n >> a >> b;

    if (a + b > n || ((a + b > 0) && (a == 0 || b == 0))) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
    int k = a + b;
    vi p1, p2;
    p1.reserve(n);
    p2.reserve(n);

    rep(i, 1, k + 1) p1.pb(i);
    rep(i, a + 1, k + 1) p2.pb(i);
    rep(i, 1, a + 1) p2.pb(i);

    rep(i, k + 1, n + 1) {
        p1.pb(i);
        p2.pb(i);
    }

    rep(i, 0, n) cout << p1[i] << (i + 1 == n ? '\n' : ' ');
    rep(i, 0, n) cout << p2[i] << (i + 1 == n ? '\n' : ' ');
}

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}