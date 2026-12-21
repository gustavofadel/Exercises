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
    int n;
    cin >> n;
    vll a(n), b(n), p(n);
    rep(i, 0, n) cin >> a[i];
    rep(i, 0, n) cin >> b[i];
    ll cur = 0;
    rep(i, 0, n) {
        cur += a[i] - b[i];
        p[i] = cur;
    }
    nth_element(p.begin(), p.begin() + n / 2, p.end());
    ll med = p[n / 2];
    ll ans = 0;
    rep(i, 0, n) ans += llabs(p[i] - med);
    cout << ans << '\n';
    return 0;
}
