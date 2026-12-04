#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define fi first
#define se second

template<class T1, class T2>
bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false; 
}
template<class T1, class T2>
bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 100'005

int n, s[MAX], t[MAX];

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    int tests; cin >> tests;
    FOR(_, 1, tests) {

        cin >> n;
        FOR(i, 1, n) cin >> s[i]; 
        FOR(i, 1, n) cin >> t[i]; 
        sort(s+1, s+1+n);
        sort(t+1, t+1+n);
    
        {

            ll evenS = 0, evenT = 0;
            FOR(i, 1, n) evenS += s[i] % 2 == 0, evenT += t[i] % 2 == 0;
            if (evenS != evenT) goto NO;
        }

        {
            bool same = true;
            FOR(i, 1, n) same &= s[i] == t[i];
            if (same) goto YES;
        }
        {

            bool S = false, T = false;
            FOR(i, 1, n-1) S |= abs(s[i] - s[i+1]) == 1;
            FOR(i, 1, n-1) T |= abs(t[i] - t[i+1]) == 1;
            if (S and T) goto YES;
            goto NO;
        }

        YES:
            cout << "Yes\n";
            goto DONE;
        NO:
            cout << "No\n";
        DONE:
            clear();
    }
}
void clear() {
    // 
}