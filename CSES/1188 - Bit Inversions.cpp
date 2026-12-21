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

struct Node {
    int len, pref0, suff0, pref1, suff1, best;
};

Node makeLeaf(char c) {
    if (c == '0') return {1, 1, 1, 0, 0, 1};
    return {1, 0, 0, 1, 1, 1};
}

Node mergeNode(const Node& L, const Node& R) {
    Node res;
    res.len = L.len + R.len;
    res.pref0 = (L.pref0 == L.len) ? L.len + R.pref0 : L.pref0;
    res.suff0 = (R.suff0 == R.len) ? R.len + L.suff0 : R.suff0;
    res.pref1 = (L.pref1 == L.len) ? L.len + R.pref1 : L.pref1;
    res.suff1 = (R.suff1 == R.len) ? R.len + L.suff1 : R.suff1;
    res.best = max({L.best, R.best, L.suff0 + R.pref0, L.suff1 + R.pref1});
    return res;
}

struct SegTree {
    int n;
    vector<Node> tree;

    SegTree(const string& s) : n(sz(s)), tree(4 * n + 4) {
        build(1, 0, n - 1, s);
    }

    void build(int node, int l, int r, const string& s) {
        if (l == r) {
            tree[node] = makeLeaf(s[l]);
            return;
        }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, s);
        build(node << 1 | 1, mid + 1, r, s);
        tree[node] = mergeNode(tree[node << 1], tree[node << 1 | 1]);
    }

    void flip(int node, int l, int r, int pos) {
        if (l == r) {
            tree[node] = (tree[node].pref0 == 1) ? makeLeaf('1') : makeLeaf('0');
            return;
        }
        int mid = (l + r) >> 1;
        if (pos <= mid) flip(node << 1, l, mid, pos);
        else flip(node << 1 | 1, mid + 1, r, pos);
        tree[node] = mergeNode(tree[node << 1], tree[node << 1 | 1]);
    }

    void flip(int pos) {
        flip(1, 0, n - 1, pos);
    }
};

int main() {
    fastio;
    string s;
    int m;
    cin >> s >> m;
    SegTree seg(s);
    rep(i, 0, m) {
        int x;
        cin >> x;
        seg.flip(x - 1);
        if (i) cout << ' ';
        cout << seg.tree[1].best;
    }
    cout << '\n';
    return 0;
}
