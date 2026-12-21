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
    vector<string> grid(n);
    rep(i, 0, n) cin >> grid[i];

    vector<vi> cnt(n + 2, vi(m + 2, 0));
    vi h(m, 0), L(m), R(m), st;
    st.reserve(m);

    rep(r, 0, n) {
        rep(c, 0, m) {
            if (grid[r][c] == '.') ++h[c];
            else h[c] = 0;
        }
        st.clear();
        rep(c, 0, m) {
            while (!st.empty() && h[st.back()] >= h[c]) st.pop_back();
            L[c] = st.empty() ? -1 : st.back();
            st.pb(c);
        }
        st.clear();
        per(c, m - 1, 0) {
            while (!st.empty() && h[st.back()] > h[c]) st.pop_back();
            R[c] = st.empty() ? m : st.back();
            st.pb(c);
        }
        rep(c, 0, m) {
            if (h[c] == 0) continue;
            int low = 0;
            if (L[c] != -1) low = max(low, h[L[c]]);
            if (R[c] != m) low = max(low, h[R[c]]);
            int high = h[c];
            if (high > low) {
                int w = R[c] - L[c] - 1;
                ++cnt[high][w];
                --cnt[low][w];
            }
        }
    }

    per(r, n, 1) {
        rep(w, 1, m + 1) {
            cnt[r][w] += cnt[r + 1][w];
        }
    }

    rep(r, 1, n + 1) {
        per(w, m, 1) cnt[r][w] += cnt[r][w + 1];
        per(w, m, 1) cnt[r][w] += cnt[r][w + 1];
        rep(w, 1, m + 1) {
            if (w > 1) cout << ' ';
            cout << cnt[r][w];
        }
        cout << '\n';
    }
    return 0;
}
