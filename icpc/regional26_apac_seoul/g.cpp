#include <bits/stdc++.h>
using namespace std;
#include <bits/extc++.h>
using namespace __gnu_pbds;
template <class T> using ordSet = tree<T, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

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

#define MAX 100'005
#define MOD

struct D{int t, w;};

int n;
D devs[MAX];

// int L = 0, ptr = 1;
// set<pii> remain;
// bool turnOn(int i) {
//     auto it = remain.find(pii(devs[i].w, i));
//     if (it == remain.end()) return false;
//     cerr << "removed " << i << '\n';
//     L++; remain.erase(it);
//     return true;
// }

// void update() {
//     while (ptr <= n and devs[ptr].t <= L) {
//         turnOn(ptr);
//         ptr++;
//     }
// }

// ll force() {
//     auto [cost, where] = *remain.begin();
//     cerr << "force: " << where << ' ' << cost << '\n';
//     turnOn(where);
//     return cost;
// }

multiset<int> all;
vector<int> gr[MAX];

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);   
    cin >> n;
    FOR(i, 1, n) cin >> devs[i].t;
    FOR(i, 1, n) cin >> devs[i].w;
    // sort(devs + 1, devs + 1 + n, [](D a, D b) {return a.t < b.t;});

    FOR(i, 1, n) gr[devs[i].t].push_back(devs[i].w);

    int forced = 0; int sum = 0;
    ll answer = 0;
    REV(k, n-1, 1) {
        for (int w: gr[k]) all.insert(w);
        sum += gr[k].size();
        // cerr << k << ' ' << sum << '\n';

        int c = sum - (n-k);
        if (c < 1) continue;
        while (c > forced) {
            assert((not all.empty()));
            auto it = all.begin();
            answer += *it;
            all.erase(it);

            forced++;
        }
    }
    cout << answer << '\n';
    // FOR(i, 1, n) remain.insert({devs[i].w, i});
    // ll answer = 0;
    // while (ptr <= n) {
    //     answer += force();
    //     update();
    // }
    // cout << answer;

}
void clear() {
    //
}