#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    vi sa(n), rnk(n + 1, -1);
    rep(i, 0, n) {
        cin >> sa[i];
        --sa[i];
        rnk[sa[i]] = i;
    }

    string ans(n, 'a');
    char cur = 'a';
    ans[sa[0]] = cur;

    rep(i, 1, n) {
        if (rnk[sa[i - 1] + 1] > rnk[sa[i] + 1]) {
            ++cur;
            if (cur > 'z') {
                cout << -1 << '\n';
                return 0;
            }
        }
        ans[sa[i]] = cur;
    }

    cout << ans << '\n';
    return 0;
}
