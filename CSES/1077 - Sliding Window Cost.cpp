#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct BIT {
    int n, maxPow;
    vll tree;

    BIT(int n) : n(n), maxPow(1), tree(n + 2, 0) {
        while ((maxPow << 1) <= n) maxPow <<= 1;
    }

    void add(int i, ll v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }

    int kth(ll target) const {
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

    vi raw(n), vals(n), id(n);
    rep(i, 0, n) {
        cin >> raw[i];
        vals[i] = raw[i];
    }

    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    rep(i, 0, n) {
        id[i] = int(lower_bound(all(vals), raw[i]) - vals.begin()) + 1;
    }

    int u = sz(vals);
    BIT cntBit(u), sumBit(u);
    int target = (k + 1) / 2;
    ll winSum = 0;

    rep(i, 0, n) {
        cntBit.add(id[i], 1);
        sumBit.add(id[i], raw[i]);
        winSum += raw[i];
        if (i >= k) {
            cntBit.add(id[i - k], -1);
            sumBit.add(id[i - k], -raw[i - k]);
            winSum -= raw[i - k];
        }
        if (i >= k - 1) {
            int midIdx = cntBit.kth(target);
            ll med = vals[midIdx - 1];
            ll leftCnt = cntBit.sum(midIdx);
            ll leftSum = sumBit.sum(midIdx);
            ll rightCnt = k - leftCnt;
            ll rightSum = winSum - leftSum;
            ll cost = (med * leftCnt - leftSum) + (rightSum - med * rightCnt);
            if (i >= k) cout << ' ';
            cout << cost;
        }
    }
    cout << '\n';
    return 0;
}
