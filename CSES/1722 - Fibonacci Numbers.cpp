#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;
using pll = pair<ll, ll>;

const ll MOD = 1e9 + 7;

pll fib(ll n) {
    if (n == 0) return {0, 1};
    auto [a, b] = fib(n >> 1);
    ll c = a * ((2 * b - a + MOD) % MOD) % MOD;
    ll d = (a * a + b * b) % MOD;
    if (n & 1) return {d, (c + d) % MOD};
    return {c, d};
}

int main() {
    fastio;
    ll n;
    cin >> n;
    cout << fib(n).first << '\n';
    return 0;
}