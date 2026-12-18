#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int findKth(int k) {
        int idx = 0;
        for (int step = 1 << 18; step > 0; step >>= 1) {
            if (idx + step <= n && tree[idx + step] < k) {
                idx += step;
                k -= tree[idx];
            }
        }
        return idx + 1;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;

    vi x(n + 1);
    BIT bit(n);
    rep(i, 1, n + 1) {
        cin >> x[i];
        bit.add(i, 1);
    }

    rep(i, 0, n) {
        int p;
        cin >> p;
        int pos = bit.findKth(p);
        bit.add(pos, -1);
        cout << x[pos] << (i + 1 == n ? '\n' : ' ');
    }

    return 0;
}