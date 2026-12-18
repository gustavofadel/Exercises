#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Project {
    int a, b;
    ll p;
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Project> proj(n);
    rep(i, 0, n) cin >> proj[i].a >> proj[i].b >> proj[i].p;

    sort(all(proj), [](const Project &x, const Project &y) {
        return x.b < y.b;
    });

    vi ends(n);
    rep(i, 0, n) ends[i] = proj[i].b;

    vll dp(n + 1, 0);
    rep(i, 0, n) {
        int idx = int(lower_bound(all(ends), proj[i].a) - ends.begin());
        dp[i + 1] = max(dp[i], dp[idx] + proj[i].p);
    }

    cout << dp[n] << '\n';
    return 0;
}