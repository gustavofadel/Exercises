#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vi p(k);
    rep(i, 0, k) cin >> p[i];

    string res(n + 1, 'L');
    rep(i, 1, n + 1) {
        for (int move : p) {
            if (i >= move && res[i - move] == 'L') {
                res[i] = 'W';
                break;
            }
        }
    }

    cout << res.substr(1) << '\n';
    return 0;
}