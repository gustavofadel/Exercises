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

constexpr int INF = 1e9;

struct SegMin {
    int n, s;
    vi tr;

    SegMin(int n) : n(n), s(1) {
        while (s < n) s <<= 1;
        tr.assign(2 * s, INF);
    }

    void set_val(int pos, int v) {
        int i = pos - 1 + s;
        tr[i] = v;
        for (i >>= 1; i >= 1; i >>= 1) tr[i] = min(tr[2 * i], tr[2 * i + 1]);
    }

    int query(int l, int r) const {
        if (l > r) return INF;
        int res = INF;
        for (l += s - 1, r += s; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, tr[l++]);
            if (r & 1) res = min(res, tr[--r]);
        }
        return res;
    }
};

struct SegMax {
    int n, s;
    vector<pair<int, int>> tr;

    SegMax(int n) : n(n), s(1) {
        while (s < n) s <<= 1;
        tr.assign(2 * s, {0, 0});
    }

    void set_val(int pos, pair<int, int> v) {
        int i = pos - 1 + s;
        tr[i] = v;
        for (i >>= 1; i >= 1; i >>= 1) tr[i] = max(tr[2 * i], tr[2 * i + 1]);
    }

    pair<int, int> query(int l, int r) const {
        if (l > r) return {0, 0};
        pair<int, int> res = {0, 0};
        for (l += s - 1, r += s; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tr[l++]);
            if (r & 1) res = max(res, tr[--r]);
        }
        return res;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;
    vi a(n + 1);
    rep(i, 1, n + 1) cin >> a[i];

    vi suf_min(n + 1, n + 1);
    per(i, n - 1, 1) suf_min[i] = min(suf_min[i + 1], a[i + 1]);

    vi R(n + 1, 0);
    rep(u, 1, n + 1) {
        int pos = (int)(lower_bound(suf_min.begin() + 1, suf_min.end(), a[u]) - suf_min.begin());
        R[u] = pos - 1;
    }

    SegMin seg_val(n);
    SegMax seg_idx(n);
    rep(i, 1, n + 1) {
        seg_val.set_val(a[i], i);
        seg_idx.set_val(i, {a[i], i});
    }

    auto erase_node = [&](int v) {
        seg_val.set_val(a[v], INF);
        seg_idx.set_val(v, {0, 0});
    };

    vi color(n + 1, 0);
    queue<int> q;
    rep(s, 1, n + 1) {
        if (color[s] != 0) continue;
        color[s] = 1;
        erase_node(s);
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            int ql = suf_min[u] + 1;
            int qr = a[u] - 1;
            while (ql <= qr) {
                int v = seg_val.query(ql, qr);
                if (v < u) {
                    color[v] = 3 - color[u];
                    erase_node(v);
                    q.push(v);
                } else {
                    break;
                }
            }
            int il = u + 1;
            int ir = R[u];
            while (il <= ir) {
                auto [val, v] = seg_idx.query(il, ir);
                if (val > a[u]) {
                    color[v] = 3 - color[u];
                    erase_node(v);
                    q.push(v);
                } else {
                    break;
                }
            }
        }
    }

    vi st1, st2;
    st1.reserve(n);
    st2.reserve(n);
    int need = 1;
    rep(i, 1, n + 1) {
        if (color[i] == 1) st1.pb(a[i]);
        else st2.pb(a[i]);
        while (true) {
            if (!st1.empty() && st1.back() == need) {
                st1.pop_back();
                ++need;
            } else if (!st2.empty() && st2.back() == need) {
                st2.pop_back();
                ++need;
            } else {
                break;
            }
        }
    }

    if (need != n + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        cout << color[i];
    }
    cout << '\n';
    return 0;
}
