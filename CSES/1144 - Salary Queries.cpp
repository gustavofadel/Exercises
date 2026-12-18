#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct Query {
    char type;
    int a, b;
};

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    vi salary(n + 1), coords;
    coords.reserve(n + q);
    rep(i, 1, n + 1) {
        cin >> salary[i];
        coords.pb(salary[i]);
    }

    vector<Query> queries(q);
    rep(i, 0, q) {
        cin >> queries[i].type >> queries[i].a >> queries[i].b;
        if (queries[i].type == '!') coords.pb(queries[i].b);
    }

    sort(all(coords));
    coords.erase(unique(all(coords)), coords.end());

    auto getId = [&](int x) {
        return int(lower_bound(all(coords), x) - coords.begin()) + 1;
    };

    BIT bit(sz(coords));
    rep(i, 1, n + 1) bit.add(getId(salary[i]), 1);

    for (const auto &qr : queries) {
        if (qr.type == '!') {
            bit.add(getId(salary[qr.a]), -1);
            salary[qr.a] = qr.b;
            bit.add(getId(salary[qr.a]), 1);
        } else {
            int hi = int(upper_bound(all(coords), qr.b) - coords.begin());
            int lo = int(lower_bound(all(coords), qr.a) - coords.begin());
            cout << bit.query(hi) - bit.query(lo) << '\n';
        }
    }

    return 0;
}