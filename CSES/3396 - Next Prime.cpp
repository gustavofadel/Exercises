#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;
using u64 = uint64_t;
using u128 = __uint128_t;

u64 modMul(u64 a, u64 b, u64 m) {
    return (u128)a * b % m;
}

u64 modPow(u64 a, u64 e, u64 m) {
    u64 res = 1;
    a %= m;
    while (e > 0) {
        if (e & 1) res = modMul(res, a, m);
        a = modMul(a, a, m);
        e >>= 1;
    }
    return res;
}

bool isPrime(u64 n) {
    if (n < 2) return false;
    static const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 p : bases) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (u64 a : bases) {
        u64 x = modPow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = modMul(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        u64 n;
        cin >> n;
        u64 cur = n + 1;
        while (!isPrime(cur)) cur++;
        cout << cur << '\n';
    }
    return 0;
}