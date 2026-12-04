#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define fi first
#define se second

template <class T1, class T2> bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a=b, true) : false;
}
template <class T1, class T2> bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a=b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 5005
#define MOD ???

const int oo = 1e9;

int k, n;
pll gift[MAX];

ll a[MAX], sum[MAX], ssq[MAX];

inline ll cost(int l, int r, ll D) {
    return (r-l+1) * D * D
        - 2 * D * (sum[r] - sum[l-1])
        + (ssq[r] - ssq[l-1]);
}

ll f[25][MAX], trace[25][MAX];

int tempAns[MAX], ans[MAX];

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> k;
    FOR(i, 1, n) {cin >> gift[i].fi; gift[i].se = i;}
    sort(gift + 1, gift + 1 + n);

    FOR(i, 1, n) a[i] = gift[i].fi;
    FOR(i, 1, n) sum[i] = sum[i-1] + a[i];
    FOR(i, 1, n) ssq[i] = ssq[i-1] + a[i] * a[i];

    memset(trace, 0x3f, sizeof (trace));
    FOR(i, 1, n) f[1][i] = cost(1, i, a[i]);
    FOR(i, 1, n) trace[1][i] = 0;
    FOR(lvl, 2, k) {
        FOR(i, 1, n) f[lvl][i] = f[lvl-1][i];
        FOR(i, 2, n)
            FOR(j, 1, i-1) 
                if (minimize(f[lvl][i], f[lvl-1][j] + cost(j+1, i, a[i])))
                    trace[lvl][i] = j;
    }

    int pos = n, lvl = k;
    while (lvl > 0) {
        int D = gift[pos].fi;
        int j = trace[lvl][pos];
        if (j > oo) goto END;
        while (pos > j) ans[gift[pos--].se] = D;
        END: lvl--;
    }

    // cout << f[k][n];
    FOR(i, 1, n) cout << ans[i] << " \n"[i == n];
}
void clear() {
    // 
}