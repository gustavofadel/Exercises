#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
#define pb push_back

int main() {
    fastio;
    string s;
    cin >> s;
    int n = sz(s);

    int cnt[26] = {0};
    for (char ch : s) cnt[ch - 'A']++;

    int maxFreq = 0;
    rep(c, 0, 26) maxFreq = max(maxFreq, cnt[c]);

    if (maxFreq > (n + 1) / 2) {
        cout << -1 << '\n';
        return 0;
    }

    string ans;
    ans.reserve(n);
    int prevChar = -1;

    rep(i, 0, n) {
        int rem = n - i;
        int forced = -1;
        rep(c, 0, 26) {
            if (2 * cnt[c] > rem) {
                forced = c;
                break;
            }
        }

        int chosen = -1;
        if (forced != -1) {
            chosen = forced;
        } else {
            rep(c, 0, 26) {
                if (cnt[c] > 0 && c != prevChar) {
                    chosen = c;
                    break;
                }
            }
        }

        ans.pb(char('A' + chosen));
        cnt[chosen]--;
        prevChar = chosen;
    }

    cout << ans << '\n';
    return 0;
}