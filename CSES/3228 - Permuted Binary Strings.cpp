#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    vi ans(n, 0);
    for (int b = 0; (1 << b) < n; ++b) {
        string q(n, '0');
        rep(i, 0, n) {
            if ((i >> b) & 1) q[i] = '1';
        }
        cout << "? " << q << endl;
        string r;
        cin >> r;
        rep(i, 0, n) {
            if (r[i] == '1') ans[i] |= (1 << b);
        }
    }

    cout << "!";
    rep(i, 0, n) cout << ' ' << ans[i] + 1;
    cout << endl;
    return 0;
}
