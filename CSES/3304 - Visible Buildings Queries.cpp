#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

const int MAXN = 100005;
const int LOG = 18;

int up[LOG][MAXN];

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi h(n + 1);
    rep(i, 1, n + 1) cin >> h[i];

    vi st;
    st.reserve(n);
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        up[0][i] = st.empty() ? n + 1 : st.back();
        st.pb(i);
    }
    up[0][n + 1] = n + 1;

    rep(k, 1, LOG) {
        rep(i, 1, n + 2) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        int cur = a, ans = 1;
        for (int k = LOG - 1; k >= 0; --k) {
            if (up[k][cur] <= b) {
                cur = up[k][cur];
                ans += (1 << k);
            }
        }
        cout << ans << '\n';
    }

    return 0;
}