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

#define MAX 100
#define MOD ???

int n, q;
bitset<105> hasM;



void clear();
main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> q;
    FOR(i, 1, n) {
        int m, c; cin >> m >> c;
        hasM[m] = true;
    }

    FOR(_, 1, q) {
        ll type, a, b; cin >> type >> a >> b;
        if (type == 1) {
            hasM[a] = true;
        } else {
            ll best = 0;
            FOR(m, 0, MAX) if (hasM[m])
                maximize(best, a * m + b * (MAX-m));
            cout << best << '\n';
        }
    }
}
void clear() {
    // 
}