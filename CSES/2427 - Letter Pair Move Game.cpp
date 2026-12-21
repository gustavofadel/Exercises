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

bool isGoal(const string& s) {
    bool seenB = false;
    for (char c : s) {
        if (c == 'B') seenB = true;
        else if (c == 'A' && seenB) return false;
    }
    return true;
}

bool solveSmallBFS(const string& start, vi& moveIdx) {
    moveIdx.clear();
    if (isGoal(start)) return true;
    int L = sz(start);
    unordered_map<string, pair<string, int>> parent;
    queue<string> q;
    parent[start] = {"", -1};
    q.push(start);
    string goal;
    while (!q.empty()) {
        string cur = q.front();
        q.pop();
        int dot = int(cur.find(".."));
        rep(i, 0, L - 1) {
            if (cur[i] != '.' && cur[i + 1] != '.') {
                string nxt = cur;
                nxt[dot] = cur[i];
                nxt[dot + 1] = cur[i + 1];
                nxt[i] = '.';
                nxt[i + 1] = '.';
                if (!parent.count(nxt)) {
                    parent[nxt] = {cur, i};
                    if (isGoal(nxt)) {
                        goal = nxt;
                        break;
                    }
                    q.push(nxt);
                }
            }
        }
        if (!goal.empty()) break;
    }
    if (goal.empty()) return false;
    string cur = goal;
    while (cur != start) {
        auto [prevStr, idx] = parent[cur];
        moveIdx.pb(idx);
        cur = prevStr;
    }
    reverse(all(moveIdx));
    return true;
}

int main() {
    fastio;
    int n;
    string s;
    cin >> n >> s;

    if (isGoal(s)) {
        cout << 0 << '\n';
        return 0;
    }

    int dot = int(s.find(".."));
    vector<string> moves;
    auto doMove = [&](int i) {
        s[dot] = s[i];
        s[dot + 1] = s[i + 1];
        s[i] = '.';
        s[i + 1] = '.';
        dot = i;
        moves.pb(s);
    };

    if (n <= 4) {
        vi seq;
        if (!solveSmallBFS(s, seq)) {
            cout << -1 << '\n';
            return 0;
        }
        for (int idx : seq) doMove(idx);
        cout << sz(moves) << '\n';
        for (const string& st : moves) cout << st << '\n';
        return 0;
    }

    int l = 0, r = 2 * n - 1;
    while (r - l + 1 > 8) {
        if (s[l] != 'A') {
            if (dot == l + 1) {
                doMove(l + 3);
                doMove(l);
            } else if (dot > l + 1) {
                doMove(l);
            }
            int posA = -1;
            rep(i, l + 2, r) {
                if (s[i] == 'A') {
                    posA = i;
                    break;
                }
            }
            doMove(posA);
        }
        if (s[r] != 'B') {
            if (dot == r - 2) {
                doMove(l + 1);
                doMove(r - 1);
            } else if (dot < r - 2) {
                doMove(r - 1);
            }
            int posB = -1;
            rep(j, l + 2, r - 1) {
                if (s[j] == 'B') {
                    posB = j;
                    break;
                }
            }
            doMove(posB - 1);
        }
        ++l;
        --r;
    }

    vi seq;
    solveSmallBFS(s.substr(l, 8), seq);
    for (int idx : seq) doMove(l + idx);

    cout << sz(moves) << '\n';
    for (const string& st : moves) cout << st << '\n';
    return 0;
}
