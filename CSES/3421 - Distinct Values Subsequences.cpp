#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using vi = vector<int>;

const ll MOD = 1e9 + 7;

int main() {
    fastio;
    int n;
    cin >> n;

    vi a(n);
    rep(i, 0, n) cin >> a[i];
    sort(all(a));

    ll ans = 1;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && a[j] == a[i]) j++;
        ans = (ans * (j - i + 1)) % MOD;
        i = j;
    }

    cout << (ans - 1 + MOD) % MOD << '\n';
    return 0;
}