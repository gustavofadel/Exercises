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

struct DSU {
    vi par, compSize;
    int comps;

    DSU(int n) : par(n + 1), compSize(n + 1, 1), comps(n) {
        iota(all(par), 0);
    }

    int find(int x) {
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (compSize[a] < compSize[b]) swap(a, b);
        par[b] = a;
        compSize[a] += compSize[b];
        --comps;
    }
};

static uint64_t packEdge(int a, int b) {
    if (a > b) swap(a, b);
    return (uint64_t(a) << 32) | uint64_t(b);
}

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;

    vector<uint64_t> edges(m);
    rep(i, 0, m) {
        int a, b;
        cin >> a >> b;
        edges[i] = packEdge(a, b);
    }
    sort(all(edges));

    vector<pair<int, int>> breaks(k);
    vector<char> broken(m, 0);
    vector<char> validBreak(k, 0);
    rep(i, 0, k) {
        int a, b;
        cin >> a >> b;
        breaks[i] = {a, b};
        uint64_t key = packEdge(a, b);
        auto it = lower_bound(all(edges), key);
        if (it != edges.end() && *it == key) {
            int idx = (int)(it - edges.begin());
            if (!broken[idx]) {
                broken[idx] = 1;
                validBreak[i] = 1;
            }
        }
    }

    DSU dsu(n);
    rep(i, 0, m) {
        if (!broken[i]) {
            int a = (int)(edges[i] >> 32);
            int b = (int)(edges[i] & 0xFFFFFFFFULL);
            dsu.unite(a, b);
        }
    }

    vi ans(k);
    per(i, k - 1, 0) {
        ans[i] = dsu.comps;
        if (validBreak[i]) {
            dsu.unite(breaks[i].first, breaks[i].second);
        }
    }

    rep(i, 0, k) {
        if (i > 0) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
