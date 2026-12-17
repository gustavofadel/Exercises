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
    int n;
    cin >> n;

    vi a(n);
    rep(i, 0, n) cin >> a[i];

    vi coords = a;
    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    vi lastPos(sz(coords), -1);
    ll ans = 0;
    int l = 0;

    rep(r, 0, n) {
        int id = int(lower_bound(all(coords), a[r]) - coords.begin());
        if (lastPos[id] >= l) l = lastPos[id] + 1;
        lastPos[id] = r;
        ans += r - l + 1;
    }

    cout << ans << '\n';
    return 0;
}