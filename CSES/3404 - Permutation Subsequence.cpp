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
    int n, m;
    cin >> n >> m;
    vi posA(n + 1, 0);
    rep(i, 1, n + 1) {
        int x;
        cin >> x;
        posA[x] = i;
    }

    vi vals, mapped;
    vals.reserve(min(n, m));
    mapped.reserve(min(n, m));
    rep(j, 0, m) {
        int x;
        cin >> x;
        if (x <= n) {
            vals.pb(x);
            mapped.pb(posA[x]);
        }
    }

    int k = sz(mapped);
    vi tails, tailIdx, prevIdx(k, -1);
    rep(i, 0, k) {
        int pos = int(lower_bound(all(tails), mapped[i]) - tails.begin());
        if (pos == sz(tails)) {
            tails.pb(mapped[i]);
            tailIdx.pb(i);
        } else {
            tails[pos] = mapped[i];
            tailIdx[pos] = i;
        }
        if (pos > 0) prevIdx[i] = tailIdx[pos - 1];
    }

    vi ans;
    if (!tailIdx.empty()) {
        for (int cur = tailIdx.back(); cur != -1; cur = prevIdx[cur]) {
            ans.pb(vals[cur]);
        }
        reverse(all(ans));
    }

    cout << sz(ans) << '\n';
    rep(i, 0, sz(ans)) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
