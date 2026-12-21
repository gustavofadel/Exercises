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

constexpr int MAXH = 500000;

int main() {
    fastio;
    int n;
    cin >> n;
    vi x(n);
    int total = 0;
    rep(i, 0, n) {
        cin >> x[i];
        total += x[i];
    }
    if (total & 1) {
        cout << -1 << '\n';
        return 0;
    }
    int half = total / 2;
    vector<bitset<MAXH + 1>> dp(n + 1);
    dp[0].set(0);
    rep(i, 0, n) {
        dp[i + 1] = dp[i] | (dp[i] << x[i]);
    }
    if (!dp[n].test(half)) {
        cout << -1 << '\n';
        return 0;
    }
    vi a, b;
    int cur = half;
    per(i, n - 1, 0) {
        if (cur >= x[i] && dp[i].test(cur - x[i])) {
            a.pb(x[i]);
            cur -= x[i];
        } else {
            b.pb(x[i]);
        }
    }
    while (!a.empty() || !b.empty()) {
        int u = a.back();
        a.pop_back();
        int v = b.back();
        b.pop_back();
        cout << u << ' ' << v << '\n';
        if (u > v) {
            a.pb(u - v);
        } else if (v > u) {
            b.pb(v - u);
        } else {
            if (a.empty() && b.empty()) break;
            if (a.empty()) a.pb(0);
            else b.pb(0);
        }
    }
    return 0;
}
