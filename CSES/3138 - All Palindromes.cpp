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
    vector<array<int, 26>> nxt(n + 3);
    vi len(n + 3, 0), link(n + 3, 0);
    len[0] = -1;
    link[0] = 0;
    len[1] = 0;
    link[1] = 0;

    int nodes = 2, last = 1;
    rep(i, 0, n) {
        int c = s[i] - 'a';
        int cur = last;
        while (i - len[cur] - 1 < 0 || s[i - len[cur] - 1] != s[i]) {
            cur = link[cur];
        }
        if (!nxt[cur][c]) {
            int nw = nodes++;
            len[nw] = len[cur] + 2;
            if (len[nw] == 1) {
                link[nw] = 1;
            } else {
                int cand = link[cur];
                while (i - len[cand] - 1 < 0 || s[i - len[cand] - 1] != s[i]) {
                    cand = link[cand];
                }
                link[nw] = nxt[cand][c];
            }
            nxt[cur][c] = nw;
        }
        last = nxt[cur][c];
        if (i) cout << ' ';
        cout << len[last];
    }
    cout << '\n';
    return 0;
}
