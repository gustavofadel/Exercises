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

struct Edge {
    int u;
    int v;
    int w;
};

struct QueryItem {
    int w;
    int qid;
    int eid;
};

struct DSU {
    vi par, compSize;

    DSU(int n) : par(n + 1), compSize(n + 1, 1) {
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
    }
};

struct TempDSU {
    vi par, rnk, ver;
    int curVer;

    TempDSU(int n) : par(n + 1), rnk(n + 1), ver(n + 1, 0), curVer(0) {}

    void reset() {
        ++curVer;
    }

    int find(int x) {
        if (ver[x] != curVer) {
            ver[x] = curVer;
            par[x] = x;
            rnk[x] = 0;
            return x;
        }
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        par[b] = a;
        if (rnk[a] == rnk[b]) ++rnk[a];
        return true;
    }
};

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    vi eu(m + 1), ev(m + 1), ew(m + 1);
    vector<Edge> sortedEdges(m);
    rep(i, 1, m + 1) {
        cin >> eu[i] >> ev[i] >> ew[i];
        sortedEdges[i - 1] = {eu[i], ev[i], ew[i]};
    }

    vector<QueryItem> qItems;
    qItems.reserve(m);
    rep(qid, 0, q) {
        int k;
        cin >> k;
        rep(j, 0, k) {
            int eid;
            cin >> eid;
            qItems.pb({ew[eid], qid, eid});
        }
    }

    sort(all(sortedEdges), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });
    sort(all(qItems), [](const QueryItem &a, const QueryItem &b) {
        if (a.w != b.w) return a.w < b.w;
        return a.qid < b.qid;
    });

    DSU dsu(n);
    TempDSU temp(n);
    vector<char> ans(q, 1);

    int qi = 0;
    int totalQ = sz(qItems);
    for (int l = 0; l < m; ) {
        int curW = sortedEdges[l].w;
        int r = l;
        while (r < m && sortedEdges[r].w == curW) ++r;

        while (qi < totalQ && qItems[qi].w == curW) {
            int qid = qItems[qi].qid;
            temp.reset();
            while (qi < totalQ && qItems[qi].w == curW && qItems[qi].qid == qid) {
                if (ans[qid]) {
                    int eid = qItems[qi].eid;
                    int ra = dsu.find(eu[eid]);
                    int rb = dsu.find(ev[eid]);
                    if (!temp.unite(ra, rb)) ans[qid] = 0;
                }
                ++qi;
            }
        }

        rep(i, l, r) {
            dsu.unite(sortedEdges[i].u, sortedEdges[i].v);
        }
        l = r;
    }

    rep(i, 0, q) {
        cout << (ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
