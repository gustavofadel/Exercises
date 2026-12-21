#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)

int main() {
    fastio;
    int n;
    cin >> n;
    int basis[30] = {};
    rep(i, 0, n) {
        int x;
        cin >> x;
        per(b, 29, 0) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                break;
            }
            x ^= basis[b];
        }
    }
    int ans = 0;
    per(b, 29, 0) {
        if ((ans ^ basis[b]) > ans) ans ^= basis[b];
    }
    cout << ans << '\n';
    return 0;
}
