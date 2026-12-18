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

    string t;
    t.reserve(2 * sz(s) + 3);
    t.pb('^');
    for (char c : s) {
        t.pb('#');
        t.pb(c);
    }
    t.pb('#');
    t.pb('$');

    int m = sz(t);
    vi rad(m, 0);
    int center = 0, rightBound = 0;
    int bestCenter = 0, bestLen = 0;

    rep(i, 1, m - 1) {
        int mirror = 2 * center - i;
        if (i < rightBound) rad[i] = min(rightBound - i, rad[mirror]);
        while (t[i + rad[i] + 1] == t[i - rad[i] - 1]) ++rad[i];
        if (i + rad[i] > rightBound) {
            center = i;
            rightBound = i + rad[i];
        }
        if (rad[i] > bestLen) {
            bestLen = rad[i];
            bestCenter = i;
        }
    }

    int start = (bestCenter - bestLen) / 2;
    cout << s.substr(start, bestLen) << '\n';
    return 0;
}
