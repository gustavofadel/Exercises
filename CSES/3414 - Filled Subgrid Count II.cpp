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

    string prevRow, curRow;
    vi height(n, 0);
    vll ans(k, 0);
    vector<pair<int, int>> st;
    st.reserve(n);

    rep(i, 0, n) {
        cin >> curRow;
        st.clear();
        ll curSum = 0;
        rep(j, 0, n) {
            if (i > 0 && curRow[j] == prevRow[j]) {
                height[j]++;
            } else {
                height[j] = 1;
            }

            if (j == 0 || curRow[j] != curRow[j - 1]) {
                st.clear();
                curSum = 0;
            }

            int h = height[j];
            int width = 1;
            while (!st.empty() && st.back().first >= h) {
                curSum -= (ll)st.back().first * st.back().second;
                width += st.back().second;
                st.pop_back();
            }
            st.pb({h, width});
            curSum += (ll)h * width;
            ans[curRow[j] - 'A'] += curSum;
        }
        swap(prevRow, curRow);
    }

    rep(c, 0, k) {
        cout << ans[c] << '\n';
    }
    return 0;
}
