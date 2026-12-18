#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct State {
    int len = 0;
    int link = -1;
    array<int, 26> nxt;

    State() { nxt.fill(-1); }
};

int main() {
    fastio;
    string s;
    cin >> s;

    int n = sz(s);
    vector<State> st(2 * n + 1);
    int szSt = 1, last = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = szSt++;
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].nxt[c] == -1) {
            st[p].nxt[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].nxt[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = szSt++;
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].nxt[c] == q) {
                    st[p].nxt[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    vi diff(n + 2, 0);
    rep(v, 1, szSt) {
        ++diff[st[st[v].link].len + 1];
        --diff[st[v].len + 1];
    }

    int cur = 0;
    rep(len, 1, n + 1) {
        cur += diff[len];
        if (len > 1) cout << ' ';
        cout << cur;
    }
    cout << '\n';
    return 0;
}
