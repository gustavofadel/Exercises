#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using u128 = __uint128_t;

const u32 BASE = 1000000000;

struct BigInt {
    vector<u32> d;

    BigInt(u64 v = 0) {
        while (v > 0) {
            d.pb(u32(v % BASE));
            v /= BASE;
        }
    }

    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
    }

    void add(const BigInt &o) {
        u64 carry = 0;
        int m = max(sz(d), sz(o.d));
        d.resize(m, 0);
        rep(i, 0, m) {
            u64 cur = u64(d[i]) + (i < sz(o.d) ? o.d[i] : 0) + carry;
            if (cur >= BASE) {
                d[i] = u32(cur - BASE);
                carry = 1;
            } else {
                d[i] = u32(cur);
                carry = 0;
            }
        }
        if (carry) d.pb(u32(carry));
    }

    void sub(const BigInt &o) {
        ll borrow = 0;
        rep(i, 0, sz(d)) {
            ll cur = ll(d[i]) - (i < sz(o.d) ? o.d[i] : 0) - borrow;
            if (cur < 0) {
                cur += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            d[i] = u32(cur);
        }
        trim();
    }

    void mul(u64 v) {
        if (v == 0 || d.empty()) {
            d.clear();
            return;
        }
        u64 carry = 0;
        for (u32 &x : d) {
            u128 cur = u128(x) * v + carry;
            x = u32(cur % BASE);
            carry = u64(cur / BASE);
        }
        while (carry > 0) {
            d.pb(u32(carry % BASE));
            carry /= BASE;
        }
    }

    int cmp(const BigInt &o) const {
        if (sz(d) != sz(o.d)) return sz(d) < sz(o.d) ? -1 : 1;
        for (int i = sz(d) - 1; i >= 0; --i) {
            if (d[i] != o.d[i]) return d[i] < o.d[i] ? -1 : 1;
        }
        return 0;
    }
};

BigInt powerBig(int base, int exp) {
    BigInt res(1);
    rep(i, 0, exp) res.mul(base);
    return res;
}

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    BigInt den = powerBig(k, n);
    BigInt num = den;
    num.mul(k);

    BigInt sumPow(0);
    rep(x, 1, k) sumPow.add(powerBig(x, n));
    num.sub(sumPow);

    BigInt numScaled = num;
    numScaled.mul(1000000);

    ll lo = 0, hi = ll(k) * 1000000LL;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        BigInt prod = den;
        prod.mul(mid);
        if (prod.cmp(numScaled) <= 0) lo = mid;
        else hi = mid - 1;
    }

    BigInt rem = numScaled;
    BigInt qd = den;
    qd.mul(lo);
    rem.sub(qd);
    rem.mul(2);

    int c = rem.cmp(den);
    if (c > 0 || (c == 0 && (lo & 1))) lo++;

    cout << lo / 1000000 << '.' << setw(6) << setfill('0') << lo % 1000000 << '\n';
    return 0;
}