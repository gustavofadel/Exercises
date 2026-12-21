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

vll build_sorted_sums(const vll &x, int start, int len) {
    vll cur = {0};
    cur.reserve(1 << len);
    vll nxt;
    nxt.reserve(1 << len);
    rep(idx, start, start + len) {
        ll v = x[idx];
        int m = sz(cur);
        nxt.resize(2 * m);
        int i = 0, j = 0, k = 0;
        while (i < m && j < m) {
            if (cur[i] <= cur[j] + v) nxt[k++] = cur[i++];
            else nxt[k++] = cur[j++] + v;
        }
        while (i < m) nxt[k++] = cur[i++];
        while (j < m) nxt[k++] = cur[j++] + v;
        cur.swap(nxt);
    }
    return cur;
}

void output_solution(const vll &x, uint64_t m1, uint64_t m2) {
    uint64_t common = m1 & m2;
    m1 ^= common;
    m2 ^= common;
    vll s1, s2;
    rep(i, 0, sz(x)) {
        if ((m1 >> i) & 1ULL) s1.pb(x[i]);
        if ((m2 >> i) & 1ULL) s2.pb(x[i]);
    }
    cout << sz(s1) << '\n';
    rep(i, 0, sz(s1)) {
        if (i) cout << ' ';
        cout << s1[i];
    }
    cout << '\n';
    cout << sz(s2) << '\n';
    rep(i, 0, sz(s2)) {
        if (i) cout << ' ';
        cout << s2[i];
    }
    cout << '\n';
}

int main() {
    fastio;
    int n;
    cin >> n;
    vll x(n);
    ll total = 0;
    rep(i, 0, n) {
        cin >> x[i];
        total += x[i];
    }

    int n1 = n / 2;
    int n2 = n - n1;
    vll A = build_sorted_sums(x, 0, n1);
    vll B = build_sorted_sums(x, n1, n2);

    auto find_two_in_half = [&](int start, int len, ll target) -> pair<uint64_t, uint64_t> {
        vll sums(1 << len, 0);
        uint64_t m1 = UINT64_MAX, m2 = UINT64_MAX;
        if (target == 0) m1 = 0;
        rep(m, 1, 1 << len) {
            int b = __builtin_ctz(m);
            sums[m] = sums[m ^ (1 << b)] + x[start + b];
            if (sums[m] == target) {
                if (m1 == UINT64_MAX) m1 = (uint64_t)m;
                else {
                    m2 = (uint64_t)m;
                    break;
                }
            }
        }
        return {m1, m2};
    };

    rep(i, 0, sz(A) - 1) {
        if (A[i] == A[i + 1]) {
            auto [m1, m2] = find_two_in_half(0, n1, A[i]);
            output_solution(x, m1, m2);
            return 0;
        }
    }
    rep(i, 0, sz(B) - 1) {
        if (B[i] == B[i + 1]) {
            auto [m1, m2] = find_two_in_half(n1, n2, B[i]);
            output_solution(x, m1 << n1, m2 << n1);
            return 0;
        }
    }

    ll L = 0, R = total;
    ll cL = 0, cR = 1LL << n;
    if (cR <= R - L + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    while (L < R) {
        ll M = L + (R - L) / 2;
        ll cM = 0;
        int j = sz(B) - 1;
        for (ll a : A) {
            while (j >= 0 && a + B[j] > M) --j;
            if (j < 0) break;
            cM += j + 1;
        }
        if (cM - cL > M - L + 1) {
            R = M;
            cR = cM;
        } else {
            L = M + 1;
            cL = cM;
        }
    }

    ll T = L;
    vector<pair<ll, ll>> matches;
    int j = sz(B) - 1;
    for (ll a : A) {
        while (j >= 0 && a + B[j] > T) --j;
        if (j < 0) break;
        if (a + B[j] == T) {
            matches.pb({a, B[j]});
            if (sz(matches) == 2) break;
        }
    }

    if (sz(matches) < 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    auto find_pair_masks = [&](int start, int len, ll t1, ll t2) -> pair<uint64_t, uint64_t> {
        vll sums(1 << len, 0);
        uint64_t r1 = UINT64_MAX, r2 = UINT64_MAX;
        if (t1 == 0) r1 = 0;
        if (t2 == 0) r2 = 0;
        rep(m, 1, 1 << len) {
            int b = __builtin_ctz(m);
            sums[m] = sums[m ^ (1 << b)] + x[start + b];
            if (r1 == UINT64_MAX && sums[m] == t1) r1 = (uint64_t)m;
            if (r2 == UINT64_MAX && sums[m] == t2) r2 = (uint64_t)m;
            if (r1 != UINT64_MAX && r2 != UINT64_MAX) break;
        }
        return {r1, r2};
    };

    auto [ma1, ma2] = find_pair_masks(0, n1, matches[0].first, matches[1].first);
    auto [mb1, mb2] = find_pair_masks(n1, n2, matches[0].second, matches[1].second);
    output_solution(x, ma1 | (mb1 << n1), ma2 | (mb2 << n1));
    return 0;
}
