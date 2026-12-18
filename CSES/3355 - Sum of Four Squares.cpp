#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using vi = vector<int>;

int main() {
    fastio;
    int t;
    cin >> t;

    vi queries(t);
    int maxN = 0;
    rep(i, 0, t) {
        cin >> queries[i];
        maxN = max(maxN, queries[i]);
    }

    vector<int16_t> firstVal(maxN + 1, -1);
    for (int a = 0; a * a <= maxN; ++a) {
        int a2 = a * a;
        for (int b = a; a2 + b * b <= maxN; ++b) {
            int s = a2 + b * b;
            if (firstVal[s] == -1) firstVal[s] = int16_t(a);
        }
    }

    for (int n : queries) {
        rep(s, 0, n / 2 + 1) {
            if (firstVal[s] != -1 && firstVal[n - s] != -1) {
                int a = firstVal[s];
                int b = int(round(sqrt(s - a * a)));
                int c = firstVal[n - s];
                int d = int(round(sqrt((n - s) - c * c)));
                cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
                break;
            }
        }
    }

    return 0;
}