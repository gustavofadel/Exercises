#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define pb push_back
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

constexpr ll NEG_INF = -4000000000000000000LL;

struct Line {
    ll a = 0, b = NEG_INF;
    inline ll eval(ll x) const { return a * x + b; }
};

struct LiChao {
    int n;
    vector<Line> tree;

    LiChao(int n) : n(n), tree(4 * max(1, n)) {}

    void addLine(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool leftBetter = nw.eval(l) > tree[node].eval(l);
        bool midBetter = nw.eval(mid) > tree[node].eval(mid);
        if (midBetter) swap(tree[node], nw);
        if (l == r) return;
        if (leftBetter != midBetter) addLine(node << 1, l, mid, nw);
        else addLine(node << 1 | 1, mid + 1, r, nw);
    }

    void addSegment(int node, int l, int r, int ql, int qr, Line nw) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            addLine(node, l, r, nw);
            return;
        }
        int mid = (l + r) >> 1;
        addSegment(node << 1, l, mid, ql, qr, nw);
        addSegment(node << 1 | 1, mid + 1, r, ql, qr, nw);
    }

    ll query(int node, int l, int r, int x) const {
        ll res = tree[node].eval(x);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (x <= mid) return max(res, query(node << 1, l, mid, x));
        return max(res, query(node << 1 | 1, mid + 1, r, x));
    }
};

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vll h(n);
    rep(i, 0, n) cin >> h[i];

    vi L(n), R(n), st;
    st.reserve(n);

    rep(i, 0, n) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        L[i] = st.empty() ? 0 : st.back() + 1;
        st.pb(i);
    }

    st.clear();
    per(i, n - 1, 0) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        R[i] = st.empty() ? n - 1 : st.back() - 1;
        st.pb(i);
    }

    int wins = n - k + 1;
    LiChao lc(wins);

    rep(i, 0, n) {
        int midL = min(L[i], R[i] - k + 1);
        int midR = max(L[i], R[i] - k + 1);
        int plateauW = min(k, R[i] - L[i] + 1);

        int l1 = max(0, L[i] - k + 1), r1 = min(wins - 1, midL);
        if (l1 <= r1) lc.addSegment(1, 0, wins - 1, l1, r1, {h[i], h[i] * (k - L[i])});

        int l2 = max(0, midL), r2 = min(wins - 1, midR);
        if (l2 <= r2) lc.addSegment(1, 0, wins - 1, l2, r2, {0, h[i] * plateauW});

        int l3 = max(0, midR), r3 = min(wins - 1, R[i]);
        if (l3 <= r3) lc.addSegment(1, 0, wins - 1, l3, r3, {-h[i], h[i] * (R[i] + 1)});
    }

    rep(w, 0, wins) {
        if (w) cout << ' ';
        cout << lc.query(1, 0, wins - 1, w);
    }
    cout << '\n';
    return 0;
}
