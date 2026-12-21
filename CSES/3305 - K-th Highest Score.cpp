#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using vi = vector<int>;

int main() {
    fastio;
    int n, k;
    cin >> n >> k;

    const int INF = 2000000000;
    vi cacheF(n + 1, -1), cacheS(n + 1, -1);

    auto askF = [&](int i) -> int {
        if (i <= 0) return INF;
        if (i > n) return -1;
        if (cacheF[i] != -1) return cacheF[i];
        cout << "F " << i << endl;
        cin >> cacheF[i];
        return cacheF[i];
    };

    auto askS = [&](int i) -> int {
        if (i <= 0) return INF;
        if (i > n) return -1;
        if (cacheS[i] != -1) return cacheS[i];
        cout << "S " << i << endl;
        cin >> cacheS[i];
        return cacheS[i];
    };

    int lo = max(0, k - n), hi = min(n, k);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (askF(mid + 1) > askS(k - mid)) lo = mid + 1;
        else hi = mid;
    }

    int ans = min(askF(lo), askS(k - lo));
    cout << "! " << ans << endl;
    return 0;
}
