#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define pb push_back
using ll = long long;
using vi = vector<int>;

const int MAXP = 2850000;

bool isComp[MAXP + 1];

bool isSquare(ll x) {
    ll r = ll(sqrtl(x));
    while (r * r < x) r++;
    while (r * r > x) r--;
    return r * r == x;
}

int main() {
    fastio;
    vi primes;
    for (int i = 2; i <= MAXP; ++i) {
        if (!isComp[i]) {
            primes.pb(i);
            if (1LL * i * i <= MAXP) {
                for (int j = i * i; j <= MAXP; j += i) isComp[j] = true;
            }
        }
    }

    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;

        if (isSquare(8 * n + 1)) {
            cout << 1 << '\n';
            continue;
        }

        ll m = 8 * n + 2;
        bool twoOk = true;
        for (int p : primes) {
            if (1LL * p * p > m) break;
            if (m % p == 0) {
                int cnt = 0;
                while (m % p == 0) {
                    m /= p;
                    cnt++;
                }
                if ((p & 3) == 3 && (cnt & 1)) {
                    twoOk = false;
                    break;
                }
            }
        }
        if (twoOk && m > 1 && (m & 3) == 3) twoOk = false;

        cout << (twoOk ? 2 : 3) << '\n';
    }

    return 0;
}