#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    string s;
    cin >> s;

    int n = sz(s);
    vi z(n, 0);
    int l = 0, r = 0;
    rep(i, 1, n) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    vi pi(n, 0);
    rep(i, 1, n) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << z[i];
    }
    cout << '\n';

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << pi[i];
    }
    cout << '\n';
    return 0;
}
