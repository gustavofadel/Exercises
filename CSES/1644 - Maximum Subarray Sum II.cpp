#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
using ll = long long;
using vll = vector<ll>;

int main() {
    fastio;
    int n, a, b;
    cin >> n >> a >> b;

    vll pref(n + 1, 0);
    rep(i, 1, n + 1) {
        ll x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }

    deque<int> dq;
    ll ans = LLONG_MIN;

    rep(i, a, n + 1) {
        int j = i - a;
        while (!dq.empty() && pref[dq.back()] >= pref[j]) dq.pop_back();
        dq.push_back(j);

        while (!dq.empty() && dq.front() < i - b) dq.pop_front();

        ans = max(ans, pref[i] - pref[dq.front()]);
    }

    cout << ans << '\n';
    return 0;
}