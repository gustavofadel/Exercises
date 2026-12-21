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

int main() {
    fastio;
    int n;
    cin >> n;
    rep(i, 0, n) {
        ll a, b, x;
        cin >> a >> b >> x;
        if (x <= a && x % gcd(a, b) == 0) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
