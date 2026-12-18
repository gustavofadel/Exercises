#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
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

    vi borders;
    for (int k = pi[n - 1]; k > 0; k = pi[k - 1]) {
        borders.pb(k);
    }
    reverse(all(borders));

    rep(i, 0, sz(borders)) {
        if (i) cout << ' ';
        cout << borders[i];
    }
    cout << '\n';
    return 0;
}
