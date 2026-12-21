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
    int S = n + 2;
    int best = n + 5;
    int bestA = 1;

    for (int a = 1; a * 2 <= S; ++a) {
        int x = a, y = S - a;
        int cnt = 0;
        while (y > 0) {
            cnt += x / y;
            if (cnt - 1 >= best) break;
            x %= y;
            swap(x, y);
        }
        if (y == 0 && x == 1 && cnt - 1 < best) {
            best = cnt - 1;
            bestA = a;
        }
    }

    int a = bestA, b = S - bestA;
    string ans;
    ans.reserve(best);
    while (a != 1 || b != 1) {
        if (a > b) {
            ans.pb('0');
            a -= b;
        } else {
            ans.pb('1');
            b -= a;
        }
    }
    reverse(all(ans));
    cout << ans << '\n';
    return 0;
}
