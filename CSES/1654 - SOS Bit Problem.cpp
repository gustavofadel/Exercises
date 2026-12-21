#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;
    vi x(n);
    int maxVal = 0;
    rep(i, 0, n) {
        cin >> x[i];
        if (x[i] > maxVal) maxVal = x[i];
    }
    int bits = 1;
    while ((1 << bits) <= maxVal) ++bits;
    int m = 1 << bits;
    int full = m - 1;
    vi sub(m, 0), sup(m, 0);
    rep(i, 0, n) {
        ++sub[x[i]];
        ++sup[x[i]];
    }
    rep(b, 0, bits) {
        int step = 1 << b;
        rep(mask, 0, m) {
            if (mask & step) {
                sub[mask] += sub[mask ^ step];
            } else {
                sup[mask] += sup[mask | step];
            }
        }
    }
    rep(i, 0, n) {
        cout << sub[x[i]] << ' ' << sup[x[i]] << ' ' << (n - sub[full ^ x[i]]) << '\n';
    }
    return 0;
}
