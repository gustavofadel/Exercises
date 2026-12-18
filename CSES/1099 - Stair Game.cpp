#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int xr = 0;
        rep(i, 1, n + 1) {
            int p;
            cin >> p;
            if ((i & 1) == 0) xr ^= p;
        }
        cout << (xr ? "first\n" : "second\n");
    }
    return 0;
}