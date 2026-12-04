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

#define log2(x) (63 - __builtin_clzll(x))

void clear();
void solve(){
    ll n,q;
    cin>>n>>q;//cerr<<n<<' '<<q<<'\n';
    vector<pll> v(q);
    for(int i=0;i<q;i++){
        cin>>v[i].first>>v[i].second;
    }
    sort(v.begin(),v.end(),[](pll a,pll b){
        if(a.second < b.second) return true;
        else if(a.second == b.second) return a.first < b.first;
        return false;
    });
    ll ans = 1, R = v[0].second;
    for(int i=1;i<q;i++){
        ll l = v[i].first;
        ll r = v[i].second;
        if(l > R){
            ans++;
            R = r;
        }
    }
    //cerr<<ans<<'\n';
    cout<<log2(ans)+1<<'\n';
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--) solve();
}
void clear() {
    // 
}