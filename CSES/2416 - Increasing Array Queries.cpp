#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pii = pair<int, int>;

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vll x(n + 1), pref(n + 1, 0);
    rep(i, 1, n + 1) {
        cin >> x[i];
        pref[i] = pref[i - 1] + x[i];
    }

    vector<vector<pii>> queries(n + 1);
    rep(i, 0, q) {
        int a, b;
        cin >> a >> b;
        queries[a].pb({b, i});
    }

    vll ans(q);
    vi st = {n + 1};
    vll stPref = {0};

    for (int i = n; i >= 1; --i) {
        while (sz(st) > 1 && x[st.back()] <= x[i]) {
            st.pop_back();
            stPref.pop_back();
        }
        ll contrib = x[i] * (st.back() - i);
        stPref.pb(stPref.back() + contrib);
        st.pb(i);

        for (auto &[b, idx] : queries[i]) {
            int lo = 1, hi = sz(st) - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (st[mid] <= b) hi = mid;
                else lo = mid + 1;
            }
            ll maxSum = (stPref.back() - stPref[lo]) + x[st[lo]] * (b - st[lo] + 1);
            ans[idx] = maxSum - (pref[b] - pref[i - 1]);
        }
    }

    rep(i, 0, q) cout << ans[i] << '\n';
    return 0;
}