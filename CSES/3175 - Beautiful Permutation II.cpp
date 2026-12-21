#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    int n;
    cin >> n;
    if (n == 1) {
        cout << "1\n";
        return 0;
    }
    if (n == 2 || n == 3) {
        cout << "NO SOLUTION\n";
        return 0;
    }

    vi ans;
    ans.reserve(n);
    int base = 0;
    int rem = n;
    while (rem >= 9) {
        ans.pb(base + 1);
        ans.pb(base + 3);
        ans.pb(base + 5);
        ans.pb(base + 2);
        ans.pb(base + 4);
        base += 5;
        rem -= 5;
    }

    static const vector<vi> tails = {
        {2, 4, 1, 3},
        {1, 3, 5, 2, 4},
        {1, 3, 5, 2, 4, 6},
        {1, 3, 5, 2, 6, 4, 7},
        {1, 3, 5, 2, 6, 8, 4, 7}
    };
    for (int v : tails[rem - 4]) ans.pb(base + v);

    rep(i, 0, n) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
