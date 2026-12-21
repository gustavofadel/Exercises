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
    vi prevDp(n, 0), curDp(n, 0);
    vll ans(k, 0);

    rep(i, 0, n) {
        cin >> curRow;
        rep(j, 0, n) {
            int val = 1;
            if (i > 0 && j > 0 && curRow[j] == prevRow[j] && curRow[j] == curRow[j - 1] && curRow[j] == prevRow[j - 1]) {
                val = 1 + min({prevDp[j], curDp[j - 1], prevDp[j - 1]});
            }
            curDp[j] = val;
            ans[curRow[j] - 'A'] += val;
        }
        swap(prevRow, curRow);
        swap(prevDp, curDp);
    }

    rep(c, 0, k) {
        cout << ans[c] << '\n';
    }
    return 0;
}
