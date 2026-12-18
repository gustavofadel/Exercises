#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

const int MAXN = 200005;
const int BLOCK = 16;
const int MAXB = (MAXN >> 4) + 5;
const int LOGB = 14;
const int INF = INT_MAX;

int a[MAXN], b[MAXN], prefMin[MAXN], suffMin[MAXN];
int st[LOGB][MAXB], lg2[MAXB];
ll pref[MAXN];

void buildRMQ(int n) {
    int numBlocks = (n + BLOCK - 1) >> 4;
    rep(blk, 0, numBlocks) {
        int start = blk << 4;
        int end = min(n, start + BLOCK);
        prefMin[start] = b[start];
        rep(i, start + 1, end) {
            prefMin[i] = min(prefMin[i - 1], b[i]);
        }
        suffMin[end - 1] = b[end - 1];
        for (int i = end - 2; i >= start; --i) {
            suffMin[i] = min(suffMin[i + 1], b[i]);
        }
        st[0][blk] = suffMin[start];
    }

    for (int j = 1; (1 << j) <= numBlocks; ++j) {
        int half = 1 << (j - 1);
        int lim = numBlocks - (1 << j) + 1;
        rep(i, 0, lim) {
            st[j][i] = min(st[j - 1][i], st[j - 1][i + half]);
        }
    }
}

inline int queryRMQ(int l, int r) {
    int bl = l >> 4, br = r >> 4;
    if (bl == br) {
        int mn = INF;
        for (int i = l; i <= r; ++i) {
            if (b[i] < mn) mn = b[i];
        }
        return mn;
    }
    int mn = min(suffMin[l], prefMin[r]);
    if (bl + 1 <= br - 1) {
        int L = bl + 1, R = br - 1;
        int lg = lg2[R - L + 1];
        mn = min(mn, min(st[lg][L], st[lg][R - (1 << lg) + 1]));
    }
    return mn;
}

int main() {
    fastio;
    int n, q;
    cin >> n >> q;

    rep(i, 0, n) cin >> a[i];

    vi ql(q), qr(q), active(q);
    rep(i, 0, q) {
        cin >> ql[i] >> qr[i];
        active[i] = i;
    }

    lg2[1] = 0;
    rep(i, 2, MAXB) lg2[i] = lg2[i >> 1] + 1;

    vll cur(q, 1);

    rep(k, 0, 30) {
        int lo = 1 << k;
        int hi = 1 << (k + 1);

        bool hasElem = false;
        pref[0] = 0;
        rep(i, 0, n) {
            if (a[i] >= lo && a[i] < hi) {
                b[i] = a[i];
                pref[i + 1] = pref[i] + a[i];
                hasElem = true;
            } else {
                b[i] = INF;
                pref[i + 1] = pref[i];
            }
        }

        if (!hasElem) {
            int nsz = 0;
            for (int id : active) {
                if (cur[id] >= hi) active[nsz++] = id;
            }
            active.resize(nsz);
            if (active.empty()) break;
            continue;
        }

        bool built = false;
        int nsz = 0;
        for (int id : active) {
            ll s = pref[qr[id]] - pref[ql[id] - 1];
            if (cur[id] >= hi) {
                cur[id] += s;
                active[nsz++] = id;
            } else if (s > 0) {
                if (!built) {
                    buildRMQ(n);
                    built = true;
                }
                if (queryRMQ(ql[id] - 1, qr[id] - 1) <= cur[id]) {
                    cur[id] += s;
                    active[nsz++] = id;
                }
            }
        }

        active.resize(nsz);
        if (active.empty()) break;
    }

    rep(i, 0, q) cout << cur[i] << '\n';
    return 0;
}