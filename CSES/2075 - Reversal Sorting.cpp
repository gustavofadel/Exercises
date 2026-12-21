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
    int l = 0, r = 0, p = 0;
    int s = 1;
    uint32_t pri = 0;
    bool rev = false;
};

vector<Node> tr;

inline int get_sz(int u) {
    return u ? tr[u].s : 0;
}

inline void pull(int u) {
    if (!u) return;
    tr[u].s = 1 + get_sz(tr[u].l) + get_sz(tr[u].r);
    if (tr[u].l) tr[tr[u].l].p = u;
    if (tr[u].r) tr[tr[u].r].p = u;
}

inline void apply_rev(int u) {
    if (u) tr[u].rev = !tr[u].rev;
}

inline void push(int u) {
    if (u && tr[u].rev) {
        swap(tr[u].l, tr[u].r);
        apply_rev(tr[u].l);
        apply_rev(tr[u].r);
        tr[u].rev = false;
    }
}

void split(int u, int k, int &a, int &b) {
    if (!u) {
        a = b = 0;
        return;
    }
    push(u);
    int ls = get_sz(tr[u].l);
    if (k <= ls) {
        split(tr[u].l, k, a, tr[u].l);
        b = u;
        pull(b);
        if (a) tr[a].p = 0;
        tr[b].p = 0;
    } else {
        split(tr[u].r, k - ls - 1, tr[u].r, b);
        a = u;
        pull(a);
        tr[a].p = 0;
        if (b) tr[b].p = 0;
    }
}

int merge_treap(int a, int b) {
    if (!a || !b) return a ? a : b;
    if (tr[a].pri > tr[b].pri) {
        push(a);
        tr[a].r = merge_treap(tr[a].r, b);
        pull(a);
        tr[a].p = 0;
        return a;
    } else {
        push(b);
        tr[b].l = merge_treap(a, tr[b].l);
        pull(b);
        tr[b].p = 0;
        return b;
    }
}

int get_pos(int u) {
    vi path;
    for (int cur = u; cur; cur = tr[cur].p) path.pb(cur);
    per(i, sz(path) - 1, 0) push(path[i]);
    int pos = get_sz(tr[u].l) + 1;
    for (int cur = u; tr[cur].p; cur = tr[cur].p) {
        int par = tr[cur].p;
        if (cur == tr[par].r) pos += get_sz(tr[par].l) + 1;
    }
    return pos;
}

int main() {
    fastio;
    int n;
    cin >> n;
    tr.resize(n + 1);
    mt19937 rng(712367821);
    int root = 0;
    rep(i, 1, n + 1) {
        int x;
        cin >> x;
        tr[x].pri = rng();
        root = merge_treap(root, x);
    }
    vector<pair<int, int>> ops;
    rep(i, 1, n + 1) {
        int pos = get_pos(i);
        if (pos > 1) {
            ops.pb({i, i + pos - 1});
            int left_part = 0, right_part = 0;
            split(root, pos, left_part, right_part);
            apply_rev(left_part);
            int first_elem = 0, rest_left = 0;
            split(left_part, 1, first_elem, rest_left);
            root = merge_treap(rest_left, right_part);
        } else {
            int first_elem = 0, rest = 0;
            split(root, 1, first_elem, rest);
            root = rest;
        }
    }
    cout << sz(ops) << '\n';
    for (auto [l, r] : ops) {
        cout << l << ' ' << r << '\n';
    }
    return 0;
}
