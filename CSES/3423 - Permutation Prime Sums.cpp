#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    int lim = 2 * n + 10;
    vector<bool> isPrime(lim + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; 1LL * i * i <= lim; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= lim; j += i) isPrime[j] = false;
        }
    }

    vi b(n + 1);
    int m = n;
    while (m > 0) {
        if (m == 1) {
            b[1] = 1;
            m = 0;
        } else {
            int p = m + 1;
            while (!isPrime[p]) ++p;
            int lo = p - m;
            rep(x, lo, m + 1) b[x] = p - x;
            m = lo - 1;
        }
    }

    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        cout << i;
    }
    cout << '\n';
    rep(i, 1, n + 1) {
        if (i > 1) cout << ' ';
        cout << b[i];
    }
    cout << '\n';
    return 0;
}
