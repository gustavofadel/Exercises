#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

constexpr int MOD = 1000000007;

int main() {
    fastio;
    int n;
    cin >> n;
    vi cnt(n + 1, 0);
    rep(i, 0, n) {
        int x;
        cin >> x;
        ++cnt[x];
    }
    vi pw2(n + 1, 1);
    rep(i, 1, n + 1) {
        pw2[i] = pw2[i - 1] * 2;
        if (pw2[i] >= MOD) pw2[i] -= MOD;
    }
    vi ans(n + 1, 0);
    per(k, n, 1) {
        int m = 0;
        for (int j = k; j <= n; j += k) m += cnt[j];
        int ways = pw2[m] - 1;
        if (ways < 0) ways += MOD;
        for (int j = 2 * k; j <= n; j += k) {
            ways -= ans[j];
            if (ways < 0) ways += MOD;
        }
        ans[k] = ways;
    }
    rep(k, 1, n + 1) {
        if (k > 1) cout << ' ';
        cout << ans[k];
    }
    cout << '\n';
    return 0;
}
