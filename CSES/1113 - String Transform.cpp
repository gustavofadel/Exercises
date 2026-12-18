#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using vi = vector<int>;

inline int charId(char c) {
    return c == '#' ? 0 : (c - 'a' + 1);
}

int main() {
    fastio;
    string bwt;
    cin >> bwt;

    int m = sz(bwt);
    array<int, 27> cnt{};
    for (char c : bwt) ++cnt[charId(c)];

    array<int, 27> pos{};
    rep(c, 1, 27) pos[c] = pos[c - 1] + cnt[c - 1];

    string firstCol(m, '#');
    rep(c, 1, 27) {
        fill(firstCol.begin() + pos[c], firstCol.begin() + pos[c] + cnt[c], char('a' + c - 1));
    }

    vi nxt(m);
    rep(i, 0, m) {
        nxt[pos[charId(bwt[i])]++] = i;
    }

    string orig;
    orig.reserve(m - 1);
    int cur = nxt[0];
    rep(i, 0, m - 1) {
        orig.push_back(firstCol[cur]);
        cur = nxt[cur];
    }

    cout << orig << '\n';
    return 0;
}
