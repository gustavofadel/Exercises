#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using pli = pair<ll, int>;

int main() {
    fastio;
    int n;
    ll x;
    cin >> n >> x;

    vector<pli> a(n);
    rep(i, 0, n) {
        cin >> a[i].first;
        a[i].second = i + 1;
    }
    sort(all(a));

    rep(i, 0, n - 2) {
        ll target = x - a[i].first;
        int l = i + 1, r = n - 1;
        while (l < r) {
            ll sum = a[l].first + a[r].first;
            if (sum == target) {
                cout << a[i].second << ' ' << a[l].second << ' ' << a[r].second << '\n';
                return 0;
            }
            if (sum < target) l++;
            else r--;
        }
    }

    cout << "IMPOSSIBLE\n";
    return 0;
}