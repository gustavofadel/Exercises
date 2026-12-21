#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    cin >> n;
    vll h(n);
    rep(i, 0, n) cin >> h[i];
    vi st;
    st.reserve(n);
    ll ans = 0;
    rep(i, 0, n + 1) {
        ll cur = (i == n ? 0 : h[i]);
        while (!st.empty() && h[st.back()] >= cur) {
            ll height = h[st.back()];
            st.pop_back();
            int left = st.empty() ? -1 : st.back();
            ans = max(ans, height * (i - left - 1));
        }
        st.pb(i);
    }
    cout << ans << '\n';
    return 0;
}
