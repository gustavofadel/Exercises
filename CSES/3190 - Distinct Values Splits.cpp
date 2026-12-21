#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const int MOD = 1000000007;

int main() {
    fastio;
    int n;
    cin >> n;
    vi x(n), comp(n);
    rep(i, 0, n) {
        cin >> x[i];
        comp[i] = x[i];
    }
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());
    vi last(sz(comp), 0);
    vi dp(n + 1, 0), pref(n + 1, 0);
    dp[0] = 1;
    pref[0] = 1;
    int l = 1;
    rep(i, 1, n + 1) {
        int id = (int)(lower_bound(all(comp), x[i - 1]) - comp.begin());
        l = max(l, last[id] + 1);
        last[id] = i;
        int cur = pref[i - 1];
        if (l >= 2) {
            cur -= pref[l - 2];
            if (cur < 0) cur += MOD;
        }
        dp[i] = cur;
        pref[i] = pref[i - 1] + dp[i];
        if (pref[i] >= MOD) pref[i] -= MOD;
    }
    cout << dp[n] << '\n';
    return 0;
}
