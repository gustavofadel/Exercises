#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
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
    while (n--) {
        ll x, y;
        cin >> x >> y;
        ll dx = x - 1, dy = y - 1;
        if (dx < dy) swap(dx, dy);
        ll ans;
        if (dx == 1 && dy == 0) {
            ans = 3;
        } else if (dx == 1 && dy == 1) {
            ans = 4;
        } else if (dx == 2 && dy == 2) {
            ans = 4;
        } else {
            ans = max((dx + 1) / 2, (dx + dy + 2) / 3);
            if ((ans & 1) != ((dx + dy) & 1)) ++ans;
        }
        cout << ans << '\n';
    }
    return 0;
}
