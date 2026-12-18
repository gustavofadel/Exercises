#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    ll fact[21];
    fact[0] = 1;
    rep(i, 1, 21) fact[i] = fact[i - 1] * i;

    int t;
    cin >> t;
    while (t--) {
        int type, n;
        cin >> type >> n;

        vi avail(n);
        iota(avail.begin(), avail.end(), 1);

        if (type == 1) {
            ll k;
            cin >> k;
            k--;
            vi perm;
            perm.reserve(n);
            for (int i = n - 1; i >= 0; --i) {
                int idx = int(k / fact[i]);
                k %= fact[i];
                perm.pb(avail[idx]);
                avail.erase(avail.begin() + idx);
            }
            rep(i, 0, n) cout << perm[i] << (i + 1 == n ? '\n' : ' ');
        } else {
            ll k = 1;
            rep(i, 0, n) {
                int x;
                cin >> x;
                int idx = int(find(avail.begin(), avail.end(), x) - avail.begin());
                k += idx * fact[n - 1 - i];
                avail.erase(avail.begin() + idx);
            }
            cout << k << '\n';
        }
    }
    return 0;
}