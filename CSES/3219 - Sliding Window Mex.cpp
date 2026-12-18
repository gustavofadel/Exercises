#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi a(n);
    rep(i, 0, n) cin >> a[i];

    vi freq(k + 1, 0);
    set<int> missing;
    rep(v, 0, k + 1) missing.insert(v);

    rep(i, 0, n) {
        if (a[i] <= k) {
            if (freq[a[i]]++ == 0) missing.erase(a[i]);
        }
        if (i >= k && a[i - k] <= k) {
            if (--freq[a[i - k]] == 0) missing.insert(a[i - k]);
        }
        if (i >= k - 1) {
            if (i >= k) cout << ' ';
            cout << *missing.begin();
        }
    }
    cout << '\n';
    return 0;
}
