#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
using ll = long long;

int main() {
    fastio;
    int n;
    cin >> n;
    int basis[30] = {};
    int rank = 0;
    rep(i, 0, n) {
        int x;
        cin >> x;
        per(b, 29, 0) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                ++rank;
                break;
            }
            x ^= basis[b];
        }
    }
    cout << (1LL << rank) << '\n';
    return 0;
}
