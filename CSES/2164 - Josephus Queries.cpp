#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)

int solve(int n, int k) {
    if (n == 1) return 1;
    int half = (n + 1) / 2;
    if (k <= half) {
        if (2 * k > n) return (2 * k) % n;
        return 2 * k;
    }
    int res = solve(n / 2, k - half);
    if (n & 1) return 2 * res + 1;
    return 2 * res - 1;
}

int main() {
    fastio;
    int q;
    cin >> q;
    while (q--) {
        int n, k;
        cin >> n >> k;
        cout << solve(n, k) << '\n';
    }
    return 0;
}