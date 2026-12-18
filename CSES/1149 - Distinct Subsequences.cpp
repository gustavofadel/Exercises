#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;

constexpr ll MOD = 1000000007LL;

int main() {
    fastio;
    string s;
    cin >> s;

    array<ll, 26> last{};
    ll dp = 1;

    for (char ch : s) {
        int c = ch - 'a';
        ll nxt = (2 * dp - last[c]) % MOD;
        if (nxt < 0) nxt += MOD;
        last[c] = dp;
        dp = nxt;
    }

    cout << (dp - 1 + MOD) % MOD << '\n';
    return 0;
}
