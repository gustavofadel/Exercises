#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)

int ask(int i) {
    cout << "? " << i << endl;
    char c;
    cin >> c;
    return c == 'R' ? 0 : 1;
}

int main() {
    fastio;
    int n;
    cin >> n;

    int l = 1, r = n + 1;
    int cl = ask(1);
    while (r - l > 1) {
        int m = l + (r - l) / 2;
        int cm = ask(m);
        if ((cl ^ cm) != ((m - l) & 1)) {
            r = m;
        } else {
            l = m;
            cl = cm;
        }
    }

    cout << "! " << l << endl;
    return 0;
}
