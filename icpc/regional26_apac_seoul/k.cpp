#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
#define fi first
#define se second

template<class T1, class T2> void minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false;
}
template<class T1, class T2> void maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 16
#define MOD

ll all[MAX+1][10];
ll total[MAX+1];
void build() {
    FOR(i, 0, 9) all[0][i] = 1;
    FOR(pos, 1, MAX) FOR(d, 0, 9) {
        for (int dPrv: {d-1, d+1}) if (0 <= dPrv and dPrv <= 9) {
            all[pos][d] += all[pos-1][dPrv];
        }
    } 
    
    FOR(pos, 0, MAX) FOR(d, 1, 9) total[pos] += all[pos][d];
    
    FOR(i, 0, MAX) cerr << total[i] << " \n"[i == MAX];
}

ll n;
ll find(ll n) {
    static int digits[MAX]; memset(digits, -0x3f, sizeof(digits));
    int len = 1; while (total[len-1] < n) n -= total[len-1], len++;
    cerr << len << '\n';

    vector<int> eligible {1, 2, 3, 4, 5, 6, 7, 8, 9};
    REV(pos, len-1, 0) {
        vector<int> newEl;
        for (int d: eligible) {
            if (all[pos][d] < n) {n -= all[pos][d]; continue;}
            digits[pos] = d;
            
            for (int dPrv: {d-1, d+1}) 
                if (0 <= dPrv and dPrv <= 9)
                    newEl.push_back(dPrv);
            break;
        }
        eligible = newEl;
        assert(digits[pos] >= 0);
        // cerr << pos << '|' << digits[pos] << ": ";
    }

    ll answer = 0;
    REV(pos, len-1, 0) answer = answer * 10 + digits[pos];
    return answer;
}   

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);   
    build();
    cin >> n;
    cout << find(n);
}
void clear() {
    //
}