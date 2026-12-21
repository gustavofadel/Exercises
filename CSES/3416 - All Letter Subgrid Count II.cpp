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
    int n, k;
    cin >> n >> k;

    vector<string> grid(n);
    rep(i, 0, n) {
        cin >> grid[i];
    }

    int fullMask = (1 << k) - 1;
    vi colMask(n);
    vector<pair<int, int>> stL;
    vi stR;
    stL.reserve(n);
    stR.reserve(n);

    ll ans = 0;
    rep(r1, 0, n) {
        fill(all(colMask), 0);
        rep(r2, r1, n) {
            const string &row = grid[r2];
            rep(c, 0, n) {
                colMask[c] |= 1 << (row[c] - 'A');
            }

            stL.clear();
            stR.clear();
            int orR = 0;
            int l = 0;

            rep(r, 0, n) {
                int v = colMask[r];
                stR.pb(v);
                orR |= v;
                while (l <= r && (((stL.empty() ? 0 : stL.back().second) | orR) == fullMask)) {
                    if (stL.empty()) {
                        int cur = 0;
                        while (!stR.empty()) {
                            int x = stR.back();
                            stR.pop_back();
                            cur |= x;
                            stL.pb({x, cur});
                        }
                        orR = 0;
                    }
                    stL.pop_back();
                    l++;
                }
                ans += l;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
