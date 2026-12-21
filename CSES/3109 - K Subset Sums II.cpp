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

struct State {
    ll sum;
    int p, cur, lim;
    bool operator>(const State& o) const {
        return sum > o.sum;
    }
};

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;
    vll a(n);
    rep(i, 0, n) cin >> a[i];
    sort(all(a));
    ll s0 = 0;
    rep(i, 0, m) s0 += a[i];
    vll ans;
    ans.reserve(k);
    ans.pb(s0);
    priority_queue<State, vector<State>, greater<State>> pq;
    if (k > 1) {
        pq.push({s0 - a[m - 1] + a[m], m - 1, m, n});
    }
    while (sz(ans) < k) {
        State st = pq.top();
        pq.pop();
        ans.pb(st.sum);
        if (st.cur + 1 < st.lim) {
            pq.push({st.sum - a[st.cur] + a[st.cur + 1], st.p, st.cur + 1, st.lim});
        }
        if (st.p > 0) {
            pq.push({st.sum - a[st.p - 1] + a[st.p], st.p - 1, st.p, st.cur});
        }
    }
    rep(i, 0, k) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
