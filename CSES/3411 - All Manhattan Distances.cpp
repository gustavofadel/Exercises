#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using vll = vector<ll>;
using i128 = __int128_t;

void printI128(i128 x) {
    if (x == 0) {
        cout << '0';
        return;
    }
    if (x < 0) {
        cout << '-';
        x = -x;
    }
    string s;
    while (x > 0) {
        s.push_back(char('0' + int(x % 10)));
        x /= 10;
    }
    reverse(all(s));
    cout << s;
}

i128 sumPairDiffs(vll &a) {
    sort(all(a));
    i128 pref = 0, total = 0;
    rep(i, 0, (int)a.size()) {
        total += i128(i) * a[i] - pref;
        pref += a[i];
    }
    return total;
}

int main() {
    fastio;
    int n;
    cin >> n;

    vll xs(n), ys(n);
    rep(i, 0, n) cin >> xs[i] >> ys[i];

    i128 ans = sumPairDiffs(xs) + sumPairDiffs(ys);
    printI128(ans);
    cout << '\n';
    return 0;
}
