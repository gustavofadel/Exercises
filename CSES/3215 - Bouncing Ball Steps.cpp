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
    int t;
    cin >> t;
    while (t--) {
        ll n, m, k;
        cin >> n >> m >> k;
        ll R = n - 1, C = m - 1;
        ll r0 = k % (2 * R);
        ll r = (r0 <= R ? r0 : 2 * R - r0) + 1;
        ll c0 = k % (2 * C);
        ll c = (c0 <= C ? c0 : 2 * C - c0) + 1;
        ll g = gcd(R, C);
        ll lcmRC = (R / g) * C;
        ll bounces = k / R + k / C - k / lcmRC;
        cout << r << ' ' << c << ' ' << bounces << '\n';
    }
    return 0;
}
