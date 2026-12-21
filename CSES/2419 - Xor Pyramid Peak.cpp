#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

int main() {
    fastio;
    int n;
    cin >> n;
    int mask = n - 1;
    int ans = 0;
    rep(i, 0, n) {
        int x;
        cin >> x;
        if ((mask & i) == i) ans ^= x;
    }
    cout << ans << '\n';
    return 0;
}
