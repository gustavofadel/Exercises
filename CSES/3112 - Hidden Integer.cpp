#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;

int main() {
    fastio;
    int lo = 1, hi = 1000000000;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        cout << "? " << mid << endl;
        string res;
        cin >> res;
        if (res == "YES") lo = mid + 1;
        else hi = mid;
    }
    cout << "! " << lo << endl;
    return 0;
}
