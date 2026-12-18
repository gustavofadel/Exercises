#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using ll = long long;
using vi = vector<int>;

const int MAXA = 1000000;

int cnt[MAXA + 1], mu[MAXA + 1];
bool isComp[MAXA + 1];

int main() {
    fastio;
    int n;
    cin >> n;

    int maxVal = 0;
    rep(i, 0, n) {
        int x;
        cin >> x;
        cnt[x]++;
        maxVal = max(maxVal, x);
    }

    vi primes;
    mu[1] = 1;
    rep(i, 2, maxVal + 1) {
        if (!isComp[i]) {
            primes.pb(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > maxVal) break;
            isComp[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }

    ll ans = 0;
    rep(d, 1, maxVal + 1) {
        if (mu[d] == 0) continue;
        ll mult = 0;
        for (int j = d; j <= maxVal; j += d) mult += cnt[j];
        ans += mu[d] * (mult * (mult - 1) / 2);
    }

    cout << ans << '\n';
    return 0;
}