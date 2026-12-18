#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi a(n), vals(n);
    rep(i, 0, n) {
        cin >> a[i];
        vals[i] = a[i];
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    rep(i, 0, n) {
        a[i] = int(lower_bound(all(vals), a[i]) - vals.begin());
    }

    vi freq(sz(vals), 0);
    int distinct = 0;

    rep(i, 0, n) {
        if (freq[a[i]]++ == 0) ++distinct;
        if (i >= k) {
            if (--freq[a[i - k]] == 0) --distinct;
        }
        if (i >= k - 1) {
            if (i >= k) cout << ' ';
            cout << distinct;
        }
    }
    cout << '\n';
    return 0;
}
