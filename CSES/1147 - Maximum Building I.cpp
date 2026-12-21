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
    int n, m;
    cin >> n >> m;
    vi h(m + 1, 0);
    int ans = 0;
    vi st;
    st.reserve(m + 1);
    rep(r, 0, n) {
        string row;
        cin >> row;
        rep(c, 0, m) {
            if (row[c] == '.') ++h[c];
            else h[c] = 0;
        }
        h[m] = 0;
        st.clear();
        rep(c, 0, m + 1) {
            while (!st.empty() && h[st.back()] > h[c]) {
                int height = h[st.back()];
                st.pop_back();
                int width = st.empty() ? c : c - st.back() - 1;
                ans = max(ans, height * width);
            }
            st.pb(c);
        }
    }
    cout << ans << '\n';
    return 0;
}
