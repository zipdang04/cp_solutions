#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
#define all(v) v.begin(), v.end()
#define fi first
#define se second

template<class T1, class T2> bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false;
}
template<class T1, class T2> bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++) 
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 100005
#define NaN -1

int n, q, a[MAX];
set<pii> all;

int R, mini, maxi;
bool odd = true;
int get(int pos) {
    assert((mini <= pos and pos <= maxi));
    if (odd) return R - (maxi - pos);
    else return R - (pos - mini);
}
void reposition() {
    if (all.empty()) return;
    int need = odd ? maxi : mini;
    while (not all.empty()) {
        auto it = odd ? (--all.end()) : all.begin();
        int pos = it -> se;
        if (it -> fi != need) break;
        a[pos] = NaN; all.erase(it);
    }

    if (all.empty()) {
        R = mini = maxi = NaN;
        return;
    }

    R = R - get(odd ? mini : maxi);
    mini = all.begin() -> fi;
    maxi = all.rbegin() -> fi;
    odd = !odd;
}

void clear();
main() {
    cin >> n;
    FOR(i, 1, n) cin >> a[i];

    mini = maxi = a[1];
    FOR(i, 1, n) minimize(mini, a[i]);
    FOR(i, 1, n) maximize(maxi, a[i]);

    FOR(i, 1, n) all.insert({a[i], i});
    R = maxi;

    cin >> q;
    FOR(_, 1, q) {
        char c; cin >> c;
        if (c == '?') {
            int p; cin >> p;
            if (a[p] == NaN) {cout << "N/A\n"; continue;}
            
            cout << get(a[p]) << '\n';
        } else {
            reposition();
        }
        // cerr << R << ' ' << mini << ' ' << maxi << '\n';

    }
}
void clear() {
    // 
}