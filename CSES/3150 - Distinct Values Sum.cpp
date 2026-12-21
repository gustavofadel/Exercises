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
    vi x(n), comp(n);
    rep(i, 0, n) {
        cin >> x[i];
        comp[i] = x[i];
    }
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());
    vi last(sz(comp), 0);
    ll ans = 0;
    rep(i, 1, n + 1) {
        int id = (int)(lower_bound(all(comp), x[i - 1]) - comp.begin());
        ans += 1LL * (i - last[id]) * (n - i + 1);
        last[id] = i;
    }
    cout << ans << '\n';
    return 0;
}
