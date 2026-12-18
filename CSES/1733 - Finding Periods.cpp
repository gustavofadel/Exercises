#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    string s;
    cin >> s;

    int n = sz(s);
    vi pi(n, 0);
    rep(i, 1, n) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    vi periods;
    for (int k = pi[n - 1]; k > 0; k = pi[k - 1]) {
        periods.pb(n - k);
    }
    periods.pb(n);

    rep(i, 0, sz(periods)) {
        if (i) cout << ' ';
        cout << periods[i];
    }
    cout << '\n';
    return 0;
}
