#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi a(n);
    rep(i, 0, n) cin >> a[i];

    vi coords = a;
    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    rep(i, 0, n) {
        a[i] = int(lower_bound(all(coords), a[i]) - coords.begin());
    }

    vi freq(sz(coords), 0);
    ll ans = 0;
    int l = 0, distinct = 0;

    rep(r, 0, n) {
        if (freq[a[r]] == 0) distinct++;
        freq[a[r]]++;

        while (distinct > k) {
            freq[a[l]]--;
            if (freq[a[l]] == 0) distinct--;
            l++;
        }

        ans += r - l + 1;
    }

    cout << ans << '\n';
    return 0;
}