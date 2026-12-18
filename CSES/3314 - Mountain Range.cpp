#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
using vi = vector<int>;
using pii = pair<int, int>;

struct SegTree {
    int n;
    vi tree;
    SegTree(int n) : n(n), tree(2 * n, 0) {}
    void update(int p, int val) {
        p += n;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = max(tree[p << 1], tree[p << 1 | 1]);
        }
    }
    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tree[l++]);
            if (!(r & 1)) res = max(res, tree[r--]);
        }
        return res;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vi h(n);
    rep(i, 0, n) cin >> h[i];

    vi leftBound(n), rightBound(n), st;
    st.reserve(n);

    rep(i, 0, n) {
        while (!st.empty() && h[st.back()] < h[i]) st.pop_back();
        leftBound[i] = st.empty() ? -1 : st.back();
        st.pb(i);
    }

    st.clear();
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && h[st.back()] < h[i]) st.pop_back();
        rightBound[i] = st.empty() ? n : st.back();
        st.pb(i);
    }

    vector<pii> order(n);
    rep(i, 0, n) order[i] = {h[i], i};
    sort(all(order));

    SegTree seg(n);
    int ans = 0;

    for (auto &[height, idx] : order) {
        int best = seg.query(leftBound[idx] + 1, rightBound[idx] - 1) + 1;
        seg.update(idx, best);
        ans = max(ans, best);
    }

    cout << ans << '\n';
    return 0;
}