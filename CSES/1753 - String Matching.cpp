#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using vi = vector<int>;

int main() {
    fastio;
    string text, pattern;
    cin >> text >> pattern;

    int n = sz(text), m = sz(pattern);
    vi pi(m, 0);
    rep(i, 1, m) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) j = pi[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        pi[i] = j;
    }

    int ans = 0, j = 0;
    rep(i, 0, n) {
        while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == m) {
            ++ans;
            j = pi[j - 1];
        }
    }

    cout << ans << '\n';
    return 0;
}
