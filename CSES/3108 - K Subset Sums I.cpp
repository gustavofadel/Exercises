#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;
    ll base = 0;
    vll a(n);
    rep(i, 0, n) {
        ll x;
        cin >> x;
        if (x < 0) {
            base += x;
            a[i] = -x;
        } else {
            a[i] = x;
        }
    }
    sort(all(a));
    using P = pair<ll, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    vll ans;
    ans.reserve(k);
    ans.pb(base);
    if (k > 1) pq.push({a[0], 0});
    while (sz(ans) < k) {
        auto [s, i] = pq.top();
        pq.pop();
        ans.pb(base + s);
        if (i + 1 < n) {
            pq.push({s + a[i + 1], i + 1});
            pq.push({s - a[i] + a[i + 1], i + 1});
        }
    }
    rep(i, 0, k) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
