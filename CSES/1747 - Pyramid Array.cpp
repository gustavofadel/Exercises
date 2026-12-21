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

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += tree[i];
        return res;
    }
};

int main() {
    fastio;
    int n;
    cin >> n;
    vector<pair<int, int>> arr(n);
    rep(i, 0, n) {
        cin >> arr[i].first;
        arr[i].second = i + 1;
    }
    sort(all(arr), greater<pair<int, int>>());

    BIT bit(n);
    ll ans = 0;
    int inserted = 0;
    for (auto [val, pos] : arr) {
        int leftLarger = bit.sum(pos - 1);
        int rightLarger = inserted - leftLarger;
        ans += min(leftLarger, rightLarger);
        bit.add(pos, 1);
        ++inserted;
    }
    cout << ans << '\n';
    return 0;
}
