#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using ll = long long;
using pll = pair<ll, ll>;

int main() {
    fastio;
    int n;
    cin >> n;

    vector<pll> tasks(n);
    rep(i, 0, n) cin >> tasks[i].first >> tasks[i].second;

    sort(all(tasks));

    ll curTime = 0, reward = 0;
    for (auto &[dur, deadline] : tasks) {
        curTime += dur;
        reward += deadline - curTime;
    }

    cout << reward << '\n';
    return 0;
}