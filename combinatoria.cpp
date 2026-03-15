//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
 
#define fs first
#define sc second
#define pb push_back
#define f(i,a,b) for( int i = a; i < b ; i++ )
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
typedef long long ll;
typedef double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e18+7;
const ll INF = 1e18+7;
const ll mod=1e9+7;
// ac cmtr;
const int MX = 1e5 +5;
 
typedef tree<
pair <ll,ll>,
null_type,
less<pair <ll,ll>>,
rb_tree_tag,
tree_order_statistics_node_update>
ordered_set;
 
#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
//---------------------------
 
ll fact[2*MX];
ll mul(ll a, ll b) {
	ll r=a*b-(ll)((long double)a*b/mod+.5)*mod;
	return r<0?r+mod:r;
}
ll bp(ll a,ll ex){
	if(ex== 0) return 1;
	ll aux = bp(a,ex/2);
	if(ex&1){
		return mul(mul(aux,aux),a);
	}
	return mul(aux,aux);
}
ll inv(ll n){return bp(n,mod-2);}
ll convi(ll n,ll k){
	ll rep = mul(inv(fact[k]),inv(fact[n-k]));
	ll ans = mul(fact[n],rep);
	return ans;
}
int main(){
    //fastio;
    ll n,k; cin >> n >> k;
    //necesario
    fact[0] = 1;
    f(i,1,2e5+5){
    	fact[i] = (fact[i-1]*i) % mod; 
    }
    ll rep = convi(n,k)// <-


  
}