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
    int n;
    cin >> n;
    vi a(n + 1);
    rep(i, 1, n + 1) cin >> a[i];

    vector<uint8_t> vis(n + 1, 0);
    vector<pair<int, int>> r1, r2;

    rep(i, 1, n + 1) {
        if (vis[i]) continue;
        vi cyc;
        int cur = i;
        while (!vis[cur]) {
            vis[cur] = 1;
            cyc.pb(cur);
            cur = a[cur];
        }
        int L = sz(cyc);
        if (L == 1) continue;
        if (L == 2) {
            r1.pb({cyc[0], cyc[1]});
        } else {
            for (int l = 0, r = L - 1; l < r; ++l, --r) {
                r1.pb({cyc[l], cyc[r]});
            }
        }
    }

    for (auto [u, v] : r1) swap(a[u], a[v]);

    rep(i, 1, n + 1) {
        if (a[i] > i) {
            r2.pb({i, a[i]});
        }
    }

    if (r1.empty()) {
        cout << 0 << '\n';
    } else if (r2.empty()) {
        cout << 1 << '\n';
        cout << sz(r1) << '\n';
        for (auto [u, v] : r1) cout << u << ' ' << v << '\n';
    } else {
        cout << 2 << '\n';
        cout << sz(r1) << '\n';
        for (auto [u, v] : r1) cout << u << ' ' << v << '\n';
        cout << sz(r2) << '\n';
        for (auto [u, v] : r2) cout << u << ' ' << v << '\n';
    }
    return 0;
}
