#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Frame {
    int preL;
    int inL;
    int len;
};

int main() {
    fastio;
    int n;
    cin >> n;

    vi pre(n), inPos(n + 1);
    rep(i, 0, n) cin >> pre[i];
    rep(i, 0, n) {
        int x;
        cin >> x;
        inPos[x] = i;
    }

    vi post;
    post.reserve(n);
    vector<Frame> st;
    st.reserve(n);
    st.pb({0, 0, n});

    while (!st.empty()) {
        Frame cur = st.back();
        st.pop_back();
        if (cur.len <= 0) continue;
        int root = pre[cur.preL];
        post.pb(root);
        int leftLen = inPos[root] - cur.inL;
        int rightLen = cur.len - 1 - leftLen;
        if (leftLen > 0) st.pb({cur.preL + 1, cur.inL, leftLen});
        if (rightLen > 0) st.pb({cur.preL + 1 + leftLen, cur.inL + leftLen + 1, rightLen});
    }

    reverse(all(post));
    rep(i, 0, n) {
        if (i > 0) cout << ' ';
        cout << post[i];
    }
    cout << '\n';
    return 0;
}
