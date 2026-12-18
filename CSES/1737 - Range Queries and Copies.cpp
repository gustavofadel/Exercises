#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;

const int MAXN = 200005;
const int MAXNODES = 5000005;

ll arr[MAXN];
ll treeSum[MAXNODES];
int treeL[MAXNODES], treeR[MAXNODES];
int nodeCnt = 0;

int build(int l, int r) {
    int id = ++nodeCnt;
    if (l == r) {
        treeSum[id] = arr[l];
        return id;
    }
    int mid = (l + r) >> 1;
    treeL[id] = build(l, mid);
    treeR[id] = build(mid + 1, r);
    treeSum[id] = treeSum[treeL[id]] + treeSum[treeR[id]];
    return id;
}

int update(int prev, int l, int r, int pos, ll val) {
    int id = ++nodeCnt;
    if (l == r) {
        treeSum[id] = val;
        return id;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        treeL[id] = update(treeL[prev], l, mid, pos, val);
        treeR[id] = treeR[prev];
    } else {
        treeL[id] = treeL[prev];
        treeR[id] = update(treeR[prev], mid + 1, r, pos, val);
    }
    treeSum[id] = treeSum[treeL[id]] + treeSum[treeR[id]];
    return id;
}

ll query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return treeSum[node];
    int mid = (l + r) >> 1;
    return query(treeL[node], l, mid, ql, qr) + query(treeR[node], mid + 1, r, ql, qr);
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(i, 1, n + 1) cin >> arr[i];

    vi roots;
    roots.reserve(q + 2);
    roots.pb(0);
    roots.pb(build(1, n));

    while (q--) {
        int type, k;
        cin >> type >> k;
        if (type == 1) {
            int a;
            ll x;
            cin >> a >> x;
            roots[k] = update(roots[k], 1, n, a, x);
        } else if (type == 2) {
            int a, b;
            cin >> a >> b;
            cout << query(roots[k], 1, n, a, b) << '\n';
        } else {
            roots.pb(roots[k]);
        }
    }

    return 0;
}