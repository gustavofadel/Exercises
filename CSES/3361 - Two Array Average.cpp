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

int main() {
    fastio;
    int n;
    cin >> n;
    vll prefA(n + 1, 0), prefB(n + 1, 0);
    rep(i, 1, n + 1) {
        ll x;
        cin >> x;
        prefA[i] = prefA[i - 1] + x;
    }
    rep(i, 1, n + 1) {
        ll x;
        cin >> x;
        prefB[i] = prefB[i - 1] + x;
    }

    int ansI = 1, ansJ = 1;
    auto consider = [&](int i, int j) {
        __int128 lhs = (__int128)(prefA[i] + prefB[j]) * (ansI + ansJ);
        __int128 rhs = (__int128)(prefA[ansI] + prefB[ansJ]) * (i + j);
        if (lhs > rhs) {
            ansI = i;
            ansJ = j;
        }
    };

    long double lo = 0.0L, hi = 1e9L + 1.0L;
    rep(iter, 0, 70) {
        long double mid = (lo + hi) * 0.5L;
        int bestI = 1, bestJ = 1;
        long double bestA = (long double)prefA[1] - mid;
        long double bestB = (long double)prefB[1] - mid;
        rep(i, 2, n + 1) {
            long double val = (long double)prefA[i] - mid * i;
            if (val > bestA) {
                bestA = val;
                bestI = i;
            }
        }
        rep(j, 2, n + 1) {
            long double val = (long double)prefB[j] - mid * j;
            if (val > bestB) {
                bestB = val;
                bestJ = j;
            }
        }
        consider(bestI, bestJ);
        if (bestA + bestB >= 0.0L) lo = mid;
        else hi = mid;
    }

    cout << ansI << ' ' << ansJ << '\n';
    return 0;
}
