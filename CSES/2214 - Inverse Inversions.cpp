#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    int n;
    ll k;
    cin >> n >> k;

    vi p(n);
    int lo = 1, hi = n;
    rep(i, 0, n) {
        ll rem = n - 1 - i;
        if (k >= rem) {
            p[i] = hi--;
            k -= rem;
        } else {
            p[i] = lo++;
        }
    }

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << p[i];
    }
    cout << '\n';
    return 0;
}
