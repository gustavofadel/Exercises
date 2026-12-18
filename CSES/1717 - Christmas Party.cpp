#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

const ll MOD = 1e9 + 7;

int main() {
    fastio;
    int n;
    cin >> n;

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    ll prev2 = 0, prev1 = 1;
    rep(i, 3, n + 1) {
        ll cur = (i - 1) * ((prev1 + prev2) % MOD) % MOD;
        prev2 = prev1;
        prev1 = cur;
    }

    cout << prev1 << '\n';
    return 0;
}