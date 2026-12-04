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

#define MAX 1005

int n, m; bool flipped = false;

string ans[MAX], finalAns[MAX];

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    int tests; cin >> tests;
    FOR(___, 1, tests) {
        cin >> n >> m; if (n > m) swap(n, m), flipped = !flipped;

        if (n <= 2) {
            if (m == 3) ans[0] = "012";
            else if (m == 6) ans[0] = "001122";
            else goto FAIL;

            if (n == 2) ans[1] = ans[0];
            goto OKE;
        }

        if (n == 4 and m > 3) swap(n, m), flipped = !flipped;
        else if (m % 3 != 0) swap(n, m), flipped = !flipped;
        else if (n % 3 == 0 and n < m) swap(n, m), flipped = !flipped;
        // cerr << "at this point: " << n << ' ' << m << '\n';
        ans[0] = "012";
        FOR(i, 1, n-1) {
            ans[i] = ans[i-1];
            if (i % 2 == 1) swap(ans[i][1], ans[i][2]);
            else swap(ans[i][0], ans[i][1]);
        }

        if (m == 4) {
            int n1 = (n % 2 == 0) ? n : (n-9);
            int n2 = (n % 2 == 0) ? 0 : 9;
            // cerr << ___ << ' ' << n1 << ' ' << n2 << '\n';

            FOR(i, 0, n1-1) ans[i] += "210102"[i % 6];
            FOR(i, n1, n-1) ans[i] += "210100221"[i-n1];

            // if (n % 6 == 0) {
            //     FOR(i, 0, n-1) 
            //     goto DONE;
            // }

            // swap(ans[0][3], ans[2][3]);
            // if (ans[n-1][2] != '2' and ans[n-2][2] != '2' and ans[n-2][3] != '2')
            //     swap(ans[n-1][2], ans[n-1][3]);
            // int k = n / 3;
            // int has[3][3] = {};
            // FOR(row, 0, n-1) has[row / k][ans[row][2] - '0']++;

            // int i0 = -1, i1 = -1, i2 = -1;
            // bool found = false;
            // FOR(j0, 0, 2) FOR(j1, 0, 2) if (j0 != j1) {
            //     int j2 = 3 - j0 - j1;
            //     if (has[0][j0] and has[1][j1] and has[2][j2]) {
            //         tie(i0, i1, i2) = tie(j0, j1, j2);
            //         found = true; 
            //         goto FOUND;
            //     }
            // }
            
            // assert(found);
            // FOUND:
            // int i[3] = {i0, i1, i2};
            // FOR(row, 0, n-1) ans[row] += char('0' + i[row / k]);

            goto OKE;
        }

        FOR(row, 0, n-1) {
            string tmp = ans[row];
            string rev = ""; REV(i, 2, 0) rev += tmp[i];
            for (int col = 2; col * 3 <= m; col++)
                if (col % 2 == 0) ans[row] += rev;
                else ans[row] += tmp;
        }

        OKE:
            cout << "Yes\n";
            // cerr << ___ << '|' << n << ' ' << m << ' ' << flipped << '\n';
            if (flipped) {
                FOR(row, 0, m-1) {
                    FOR(col, 0, n-1) cout << ans[col][row];
                    cout << '\n';
                }
                // FOR(row, 0, n-1) finalAns[row] = ans[row];
                
                // swap(n, m);
                // ans[0] = ""; FOR(i, 1, m) ans[0] += ' ';
                // FOR(i, 1, n-1) ans[i] = ans[0];

                // FOR(i, 0, n-1) FOR(j, 0, m-1) ans[i][j] = finalAns[j][i];
            }   
            else 
                FOR(i, 0, n-1) cout << ans[i] << '\n';

            goto DONE;
        FAIL:
            cout << "No\n";
            goto DONE;
        DONE:
            clear();
    }
}
void clear() {
    flipped = false;
    int N = max(n, m);
    FOR(i, 1, N+1) ans[i] = "";
}