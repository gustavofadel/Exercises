#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;
    vi a(n);
    rep(i, 0, n) cin >> a[i];
    int steps = n - k;
    int len = n;
    for (int b = 0; (1 << b) <= steps; ++b) {
        if ((steps >> b) & 1) {
            int d = 1 << b;
            len -= d;
            rep(i, 0, len) a[i] ^= a[i + d];
        }
    }
    rep(i, 0, k) {
        if (i > 0) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
    return 0;
}
