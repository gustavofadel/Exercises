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
    set<pair<int, int>> st;

    auto change = [&](int id, int delta) {
        if (freq[id] > 0) st.erase({-freq[id], id});
        freq[id] += delta;
        if (freq[id] > 0) st.insert({-freq[id], id});
    };

    rep(i, 0, n) {
        change(a[i], 1);
        if (i >= k) change(a[i - k], -1);
        if (i >= k - 1) {
            if (i >= k) cout << ' ';
            cout << vals[st.begin()->second];
        }
    }
    cout << '\n';
    return 0;
}
