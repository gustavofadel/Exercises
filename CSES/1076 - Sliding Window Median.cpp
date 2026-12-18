#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using vi = vector<int>;

struct BIT {
    int n, maxPow;
    vi tree;

    BIT(int n) : n(n), maxPow(1), tree(n + 2, 0) {
        while ((maxPow << 1) <= n) maxPow <<= 1;
    }

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int kth(int target) const {
        int idx = 0;
        for (int step = maxPow; step > 0; step >>= 1) {
            if (idx + step <= n && tree[idx + step] < target) {
                idx += step;
                target -= tree[idx];
            }
        }
        return idx + 1;
    }
};

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi a(n), vals(n);
    rep(i, 0, n) {
        cin >> a[i];
        vals[i] = a[i];
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    rep(i, 0, n) {
        a[i] = int(lower_bound(all(vals), a[i]) - vals.begin()) + 1;
    }

    BIT bit(sz(vals));
    int target = (k + 1) / 2;

    rep(i, 0, n) {
        bit.add(a[i], 1);
        if (i >= k) bit.add(a[i - k], -1);
        if (i >= k - 1) {
            if (i >= k) cout << ' ';
            cout << vals[bit.kth(target) - 1];
        }
    }
    cout << '\n';
    return 0;
}
