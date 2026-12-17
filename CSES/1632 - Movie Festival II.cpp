#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
using pii = pair<int, int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    vector<pii> movies(n);
    rep(i, 0, n) cin >> movies[i].second >> movies[i].first;
    sort(all(movies));

    multiset<int> endTimes;
    rep(i, 0, k) endTimes.insert(0);

    int ans = 0;
    for (auto &[endT, startT] : movies) {
        auto it = endTimes.upper_bound(startT);
        if (it != endTimes.begin()) {
            --it;
            endTimes.erase(it);
            endTimes.insert(endT);
            ans++;
        }
    }

    cout << ans << '\n';
    return 0;
}