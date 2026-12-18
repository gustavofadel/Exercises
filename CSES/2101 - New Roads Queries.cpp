#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct PersistentTimeDSU {
    vi parent, compSz, edgeTime;

    PersistentTimeDSU(int n) : parent(n + 1), compSz(n + 1, 1), edgeTime(n + 1, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int findRoot(int x) const {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    void unite(int a, int b, int day) {
        a = findRoot(a);
        b = findRoot(b);
        if (a == b) return;
        if (compSz[a] < compSz[b]) swap(a, b);
        parent[b] = a;
        compSz[a] += compSz[b];
        edgeTime[b] = day;
    }

    int query(int a, int b) const {
        if (a == b) return 0;
        int da = 0, db = 0;
        int ra = a, rb = b;
        while (parent[ra] != ra) {
            ra = parent[ra];
            ++da;
        }
        while (parent[rb] != rb) {
            rb = parent[rb];
            ++db;
        }
        if (ra != rb) return -1;

        int ans = 0;
        while (da > db) {
            ans = max(ans, edgeTime[a]);
            a = parent[a];
            --da;
        }
        while (db > da) {
            ans = max(ans, edgeTime[b]);
            b = parent[b];
            --db;
        }
        while (a != b) {
            ans = max({ans, edgeTime[a], edgeTime[b]});
            a = parent[a];
            b = parent[b];
        }
        return ans;
    }
};

int main() {
    fastio;
    int n, m, q;
    cin >> n >> m >> q;

    PersistentTimeDSU dsu(n);
    rep(day, 1, m + 1) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a, b, day);
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << dsu.query(a, b) << '\n';
    }

    return 0;
}
