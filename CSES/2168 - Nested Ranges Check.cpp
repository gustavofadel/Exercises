#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

struct Range {
    int l, r, idx;
};

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Range> a(n);
    rep(i, 0, n) {
        cin >> a[i].l >> a[i].r;
        a[i].idx = i;
    }

    sort(all(a), [](const Range &x, const Range &y) {
        if (x.l != y.l) return x.l < y.l;
        return x.r > y.r;
    });

    vi contains(n, 0), contained(n, 0);

    int minR = INT_MAX;
    for (int i = n - 1; i >= 0; --i) {
        if (a[i].r >= minR) contains[a[i].idx] = 1;
        minR = min(minR, a[i].r);
    }

    int maxR = 0;
    rep(i, 0, n) {
        if (a[i].r <= maxR) contained[a[i].idx] = 1;
        maxR = max(maxR, a[i].r);
    }

    rep(i, 0, n) cout << contains[i] << (i + 1 == n ? '\n' : ' ');
    rep(i, 0, n) cout << contained[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}