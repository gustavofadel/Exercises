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
    int n;
    cin >> n;
    int m = n * (n - 1) / 2;
    vll b(m);
    rep(i, 0, m) cin >> b[i];
    sort(all(b));

    vll vals;
    vi origCnt;
    for (ll x : b) {
        if (vals.empty() || vals.back() != x) {
            vals.pb(x);
            origCnt.pb(1);
        } else {
            ++origCnt.back();
        }
    }
    int u = sz(vals);

    auto getId = [&](ll x) {
        auto it = lower_bound(all(vals), x);
        if (it == vals.end() || *it != x) return -1;
        return int(it - vals.begin());
    };

    vll fallback;
    int maxCand = min(n, m - 1);
    rep(idx, 2, maxCand + 1) {
        if (idx > 2 && b[idx] == b[idx - 1]) continue;
        ll sum012 = b[0] + b[1] + b[idx];
        if (sum012 % 2 != 0) continue;
        ll half = sum012 / 2;
        ll a0 = half - b[idx];
        ll a1 = half - b[1];
        ll a2 = half - b[0];
        if (a0 < 1 || a0 > a1 || a1 > a2) continue;

        vi cnt = origCnt;
        auto removeVal = [&](ll x) {
            int id = getId(x);
            if (id == -1 || cnt[id] == 0) return false;
            --cnt[id];
            return true;
        };

        if (!removeVal(b[0]) || !removeVal(b[1]) || !removeVal(b[idx])) continue;

        vll a = {a0, a1, a2};
        int ptr = 0;
        bool ok = true;
        rep(k, 3, n) {
            while (ptr < u && cnt[ptr] == 0) ++ptr;
            if (ptr == u) {
                ok = false;
                break;
            }
            ll ak = vals[ptr] - a0;
            if (ak < a.back()) {
                ok = false;
                break;
            }
            rep(i, 0, k) {
                if (!removeVal(a[i] + ak)) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
            a.pb(ak);
        }

        if (ok) {
            if (a.back() <= 1000000000LL) {
                rep(i, 0, n) {
                    if (i) cout << ' ';
                    cout << a[i];
                }
                cout << '\n';
                return 0;
            }
            fallback = a;
        }
    }

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << fallback[i];
    }
    cout << '\n';
    return 0;
}
