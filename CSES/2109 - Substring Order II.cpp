#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct State {
    int len = 0;
    int link = -1;
    array<int, 26> nxt;

    State() { nxt.fill(-1); }
};

int main() {
    fastio;
    string s;
    ll k;
    cin >> s >> k;

    int n = sz(s);
    vector<State> st(2 * n + 1);
    vll occ(2 * n + 1, 0);
    int szSt = 1, last = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = szSt++;
        st[cur].len = st[last].len + 1;
        occ[cur] = 1;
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

    vi cnt(n + 1, 0);
    rep(v, 0, szSt) ++cnt[st[v].len];
    rep(i, 1, n + 1) cnt[i] += cnt[i - 1];
    vi order(szSt);
    per(v, szSt - 1, 0) order[--cnt[st[v].len]] = v;

    per(i, szSt - 1, 1) {
        int v = order[i];
        occ[st[v].link] += occ[v];
    }

    vll sub(szSt, 0);
    per(i, szSt - 1, 0) {
        int v = order[i];
        sub[v] = (v == 0 ? 0 : occ[v]);
        rep(c, 0, 26) {
            int to = st[v].nxt[c];
            if (to != -1) sub[v] += sub[to];
        }
    }

    string ans;
    int u = 0;
    while (k > 0) {
        if (u != 0) {
            if (k <= occ[u]) break;
            k -= occ[u];
        }
        rep(c, 0, 26) {
            int to = st[u].nxt[c];
            if (to == -1) continue;
            if (k <= sub[to]) {
                ans.pb(char('a' + c));
                u = to;
                break;
            }
            k -= sub[to];
        }
    }

    cout << ans << '\n';
    return 0;
}
