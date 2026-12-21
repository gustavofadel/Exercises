#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;
    vi a(n), b(n);
    rep(i, 0, n) cin >> a[i];
    rep(i, 0, n) cin >> b[i];

    if (n == 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vi c(n);
    if (n == 3) {
        rep(i, 0, n) c[i] = 6 - a[i] - b[i];
    } else {
        rep(i, 0, n) c[i] = i + 1;
        rep(i, 0, n) {
            if (c[i] == a[i] || c[i] == b[i]) {
                rep(j, 0, 4) {
                    if (j != i && c[j] != a[i] && c[j] != b[i] && c[i] != a[j] && c[i] != b[j]) {
                        swap(c[i], c[j]);
                        break;
                    }
                }
            }
        }
    }

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << c[i];
    }
    cout << '\n';
    return 0;
}
