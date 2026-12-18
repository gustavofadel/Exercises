#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

const int MAXN = 1000000;
const ll MOD = 1e9 + 7;

int dp0[MAXN + 1], dp1[MAXN + 1];

int main() {
    fastio;
    dp0[1] = 1;
    dp1[1] = 1;

    rep(i, 2, MAXN + 1) {
        dp0[i] = (4LL * dp0[i - 1] + dp1[i - 1]) % MOD;
        dp1[i] = (dp0[i - 1] + 2LL * dp1[i - 1]) % MOD;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << (dp0[n] + dp1[n]) % MOD << '\n';
    }

    return 0;
}