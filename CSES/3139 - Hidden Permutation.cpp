#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
#define sz(x) (int)(x).size()
using vi = vector<int>;

bool ask(int i, int j) {
    cout << "? " << i << ' ' << j << endl;
    string res;
    cin >> res;
    return res == "YES";
}

void mergeSort(vi &ord, int l, int r, vi &tmp) {
    if (r - l <= 1) return;
    int m = l + (r - l) / 2;
    mergeSort(ord, l, m, tmp);
    mergeSort(ord, m, r, tmp);
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (ask(ord[i], ord[j])) tmp[k++] = ord[i++];
        else tmp[k++] = ord[j++];
    }
    while (i < m) tmp[k++] = ord[i++];
    while (j < r) tmp[k++] = ord[j++];
    rep(idx, l, r) ord[idx] = tmp[idx];
}

int main() {
    fastio;
    int n;
    cin >> n;
    vi ord(n), tmp(n);
    rep(i, 0, n) ord[i] = i + 1;
    mergeSort(ord, 0, n, tmp);
    vi ans(n + 1);
    rep(i, 0, n) ans[ord[i]] = i + 1;
    cout << "!";
    rep(i, 1, n + 1) cout << ' ' << ans[i];
    cout << endl;
    return 0;
}
