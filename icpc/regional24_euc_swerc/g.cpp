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

#define MAX 1005
#define MOD ???


void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    ll R,n;
    cin>>R>>n;
    vector<ll> a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    ll l=0,r=R;
    for(ll x:a){
        l += x;
        r += x;
        maximize(l,0);
        maximize(r,0);
        minimize(l,R);
        minimize(r,R);
    }
    if(l == r) cout<<l;
    else cout<<"uncertain";
}
void clear() {
    // 
}