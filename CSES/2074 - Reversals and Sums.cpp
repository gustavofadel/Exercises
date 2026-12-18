#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

struct Node {
    ll val, sum;
    uint32_t prio;
    int sz;
    bool rev;
    Node *l, *r;

    Node(ll v) : val(v), sum(v), prio(rng()), sz(1), rev(false), l(nullptr), r(nullptr) {}
};

inline int getSz(Node *t) {
    return t ? t->sz : 0;
}

inline ll getSum(Node *t) {
    return t ? t->sum : 0;
}

inline void push(Node *t) {
    if (t && t->rev) {
        swap(t->l, t->r);
        if (t->l) t->l->rev ^= true;
        if (t->r) t->r->rev ^= true;
        t->rev = false;
    }
}

inline void pull(Node *t) {
    if (t) {
        t->sz = 1 + getSz(t->l) + getSz(t->r);
        t->sum = t->val + getSum(t->l) + getSum(t->r);
    }
}

void split(Node *t, int k, Node *&a, Node *&b) {
    if (!t) {
        a = b = nullptr;
        return;
    }
    push(t);
    int leftSz = getSz(t->l);
    if (leftSz >= k) {
        split(t->l, k, a, t->l);
        b = t;
    } else {
        split(t->r, k - leftSz - 1, t->r, b);
        a = t;
    }
    pull(t);
}

Node *merge(Node *a, Node *b) {
    if (!a || !b) return a ? a : b;
    if (a->prio > b->prio) {
        push(a);
        a->r = merge(a->r, b);
        pull(a);
        return a;
    }
    push(b);
    b->l = merge(a, b->l);
    pull(b);
    return b;
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;

    vector<Node> pool;
    pool.reserve(n);
    Node *root = nullptr;
    rep(i, 0, n) {
        ll x;
        cin >> x;
        pool.emplace_back(x);
        root = merge(root, &pool.back());
    }

    while (m--) {
        int type, a, b;
        cin >> type >> a >> b;
        Node *t1, *t2, *t3;
        split(root, b, t1, t3);
        split(t1, a - 1, t1, t2);
        if (type == 1) {
            if (t2) t2->rev ^= true;
        } else {
            cout << getSum(t2) << '\n';
        }
        root = merge(merge(t1, t2), t3);
    }

    return 0;
}
