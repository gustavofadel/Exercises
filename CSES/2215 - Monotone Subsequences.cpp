#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
using ll = long long;

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        if (1LL * k * k < n) {
            cout << "IMPOSSIBLE\n";
            continue;
        }
        bool first = true;
        for (int l = 1; l <= n; l += k) {
            int r = min(n, l + k - 1);
            per(x, r, l) {
                if (!first) cout << ' ';
                first = false;
                cout << x;
            }
        }
        cout << '\n';
    }
    return 0;
}
