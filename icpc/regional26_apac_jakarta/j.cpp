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

#define log2(num) (63 - __builtin_clzll(num))

#define MAX 11
#define MOD ???
#define FAIL {cout << "No\n"; exit(0);}

// ll C[MAX+1][MAX+1];
// void buildC() {
//     FOR(i, 0, MAX) C[0][i] = 1;
//     FOR(i, 0, MAX) C[i][0] = 1;
//     FOR(i, 1, MAX) FOR(j, 1, MAX) C[i][j] = C[i-1][j] + C[i][j-1];
// }

int n, p[1 << MAX], ALL;
string s[1 << MAX];
int dotR[1 << MAX], dotC[1 << MAX];
unordered_map<int, int> p2i;
unordered_map<ll, int> num2msk;
ll msk2num[1 << MAX];
void build() {
    FOR(i, 0, ALL) FOR(j, 0, ALL)
        dotR[i] += s[i][j] == '.',
        dotC[j] += s[i][j] == '.';
    FOR(i, 0, n-1) p2i[p[i]] = i;

    msk2num[0] = 1; num2msk[1] = 0;
    FOR(mask, 1, ALL) {
        int big = log2(mask);
        int submask = mask ^ (1 << big);
        ll num = msk2num[submask] * p[big];

        msk2num[mask] = num;
        num2msk[num] = mask;
        // cerr << bitset<5>(mask) << ' ' << big << ' ' << num << '\n';
    }
}

ll A[1 << MAX], B[1 << MAX];
int rowP[1 << MAX], colP[1 << MAX];
void stage1() {
    const int NEED = 1 << (n-1);
    // rows
    int ptr = 0;
    FOR(i, 0, ALL) if (dotR[i] == NEED) {
        if (ptr >= n) FAIL;
        
        // cerr << i << ' ' << ptr << '\n';
        A[i] = p[ptr]; rowP[ptr] = i; 
        ptr++;
    }
    if (ptr < n) FAIL;

    // cols
    FOR(j, 0, ALL) if (dotC[j] == NEED) {
        int i = 0;
        for (; i <= ALL and (s[i][j] == '.' or A[i] <= 0); i++);
        if (i > ALL) FAIL;

        
        int where = p2i[A[i]];
        // cerr << j << ' ' << i << ' ' << where << '\n';
        if (not (colP[where] < 0)) FAIL;    // already
        
        B[j] = p[where]; colP[where] = j;
    }

    FOR(j, 0, n-1) if (colP[j] < 0) FAIL;
}

void stage2() {
    FOR(row, 0, ALL) if (A[row] <= 0) {
        ll value = 1;
        FOR(i, 0, n-1) {
            int col = colP[i];
            if (s[row][col] == '#') value *= p[i];
        }
        A[row] = value;
    }
    FOR(col, 0, ALL) if (B[col] <= 0) {
        ll value = 1;
        FOR(i, 0, n-1) {
            int row = rowP[i];
            if (s[row][col] == '#') value *= p[i];
        }
        B[col] = value;
    }
}

ll realGcd(ll a, ll b) {
    int mskA = num2msk[a], mskB = num2msk[b];
    return msk2num[mskA & mskB];
}
void check() {
    // cerr << unordered_set<ll>(A, A + ALL + 1).size() << '\n';
    // cerr << unordered_set<ll>(B, B + ALL + 1).size() << '\n';
    if (unordered_set<ll>(A, A + ALL + 1).size() != ALL+1) FAIL;
    if (unordered_set<ll>(B, B + ALL + 1).size() != ALL+1) FAIL;

    FOR(row, 0, ALL) FOR(col, 0, ALL) {
        ll g = realGcd(A[row], B[col]);
        char need = (g == 1) ? '.' : '#';
        // cerr << row << ' ' << col << ' ' << g << ' ' << need << '\n';
        if (s[row][col] != need) FAIL;
    }
}

void clear();
main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n; ALL = (1 << n) - 1;
    FOR(i, 0, n-1) cin >> p[i];
    FOR(i, 0, ALL) cin >> s[i];

    sort(p, p+n);
    memset(rowP, -0x3f, sizeof(rowP));
    memset(colP, -0x3f, sizeof(colP));

    build();
    stage1();
    // FOR(i, 0, n-1) cerr << rowP[i] << " \n"[i == n-1];
    // FOR(i, 0, n-1) cerr << colP[i] << " \n"[i == n-1];
    stage2();
    // FOR(i, 0, ALL) cerr << A[i] << " \n"[i == ALL];
    // FOR(i, 0, ALL) cerr << B[i] << " \n"[i == ALL];

    check();
    cout << "Yes\n";
    FOR(i, 0, ALL) cout << A[i] << " \n"[i == ALL];
    FOR(i, 0, ALL) cout << B[i] << " \n"[i == ALL];
}
void clear() {
    // 
}