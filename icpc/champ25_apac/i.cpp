#include <bits/stdc++.h>
using namespace std;
/*
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<int, nuint_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
*/

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
template <class T> using PQMax = priority_queue<T>;
template <class T> using PQMin = priority_queue<T, vector<T>, greater<T>>;
template <class T1, class T2>
bool maximize(T1 &a, T2 b){
    return (b > a) ? (a = b, true) : false;
}
template <class T1, class T2>
bool minimize(T1 &a, T2 b){
    return (b < a) ? (a = b, true) : false;
}

/*
struct Node
{
    int node, len;
    Node() {node = len = 0;}
    Node(int node, int len) {this -> node = node, this -> len = len;}
};
typedef vector<Node> vg;
*/

#define fi first
#define se second

#define FOR(i, a, b) for(auto i = (a); i <= (b); i++)
#define REV(i, b, a) for(auto i = (b); i >= (a); i--)

#define testBit(n, bit) (((n) >> (bit)) & 1)
#define flipBit(n, bit) ((n) ^ (1ll << (bit)))
#define cntBit(n) __builtin_popcountll(n)
#define log2(n) (63 - __builtin_clzll(n))
#define CURRENT_TIMESTAMP chrono::steady_clock::now().time_since_epoch().count()
#define randomize mt19937_64 mt(CURRENT_TIMESTAMP)

#define MAX 1000001
#define MOD 1000000007

#define U 20
int n, q;

inline int sq(const int best) {
    int e = (sqrtf(best));
    e += (1ll*e*e < best);
    return e;

};
inline ll cal(int h2, int add) {
    ll answer = 0;
    for (int o = add; o * o <= h2; o += U) {
        int o2 = o*o, a2 = h2 - o2;
        int a = sq(a2);
        if (a*a == a2 and a % U == add and o2 > a2) continue;
        
        int mul = 1 + (o2 != a2 and o2 != 0 and a2 != 0);
        
        int best = max(o2, a2);
        int sz = sq(best);
        sz = max(sz-add, 0);
        sz = sz / U + (sz % U > 0);
        sz *= 2;
        sz += (add > 0);
    
        if (sz <= n)
            answer += (n-sz+1) * (n-sz+1) * mul;
        
        if (a * a == a2) {
            if ((o + add) % U != 0) continue;
            if ((a + add) % U != 0) continue;
            if (sz < n) return -1;
        }
        
    }
    return answer;
}
ll cal(int s) {
    s /= 2;
    ll a1 = cal(s, 0);
    ll a2 = cal(s, U/2);
    if (a1 == -1 or a2 == -1) return -1;
    ll answer = a1 + a2;
    return answer;
}

main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin >> n >> q;
    FOR(_, 1, q) {
        static string _s; cin >> _s;
        int s = 0; 
        for (char c: _s) if (isdigit(c)) s = s * 10 + c - '0';
        s *= 4;
        
        if (s == n*n*U*U) {
            cout << "1\n"; continue;
        }
        ll answer = 0;
        answer = cal(s);
        cout << answer << '\n';
    }
}