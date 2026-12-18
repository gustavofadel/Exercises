#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

constexpr ll INF = 4000000000000000000LL;

int n, k;
vll costMat, dp, ndp;

inline ll getCost(int l, int r) {
    return costMat[size_t(l) * (n + 1) + r];
}

void compute(int l, int r, int optL, int optR) {
    if (l > r) return;
    int mid = (l + r) >> 1;
    ll bestVal = INF;
    int bestJ = optL;
    int upper = min(optR, mid - 1);
    rep(j, optL, upper + 1) {
        ll cand = dp[j] + getCost(j + 1, mid);
        if (cand < bestVal) {
            bestVal = cand;
            bestJ = j;
        }
    }
    ndp[mid] = bestVal;
    compute(l, mid - 1, optL, bestJ);
    compute(mid + 1, r, bestJ, optR);
}

int main() {
    fastio;
    cin >> n >> k;

    vll prefC(n + 1, 0), prefW(n + 1, 0);
    rep(i, 1, n + 1) {
        ll c;
        cin >> c;
        prefC[i] = prefC[i - 1] + c;
        prefW[i] = prefW[i - 1] + c * i;
    }

    costMat.assign(size_t(n + 1) * (n + 1), 0);
    rep(l, 1, n + 1) {
        int med = l;
        rep(r, l, n + 1) {
            ll tot = prefC[r] - prefC[l - 1];
            while (med < r && (prefC[med] - prefC[l - 1]) * 2 < tot) ++med;
            ll leftCost = med * (prefC[med] - prefC[l - 1]) - (prefW[med] - prefW[l - 1]);
            ll rightCost = (prefW[r] - prefW[med]) - med * (prefC[r] - prefC[med]);
            costMat[size_t(l) * (n + 1) + r] = leftCost + rightCost;
        }
    }

    dp.assign(n + 1, INF);
    ndp.assign(n + 1, INF);
    rep(i, 1, n + 1) dp[i] = getCost(1, i);

    rep(t, 2, k + 1) {
        compute(t, n, t - 1, n - 1);
        dp.swap(ndp);
    }

    cout << dp[n] << '\n';
    return 0;
}
