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
        ll n, m;
        cin >> n >> m;
        ll R = n - 1, C = m - 1;
        ll g = gcd(R, C);
        ll rp = R / g, cp = C / g;
        ll L = rp * C;
        ll steps = 2 * L;
        ll cells = L + 1 - ((rp - 1) * (cp - 1)) / 2;
        cout << steps << ' ' << cells << '\n';
    }
    return 0;
}
