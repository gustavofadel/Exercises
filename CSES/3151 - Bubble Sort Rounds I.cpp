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

int main() {
    fastio;
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    rep(i, 0, n) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(all(a));
    int ans = 0;
    rep(i, 0, n) {
        ans = max(ans, a[i].second - i);
    }
    cout << ans << '\n';
    return 0;
}
