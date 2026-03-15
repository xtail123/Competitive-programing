//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
 
//#define pi acos(-1);
#define fs first
#define sc second
#define pb push_back
#define mp make_pair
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
const ll MOD=1e9+7;
const ll mod=1e9;
// ac cmtr;
const int MX = 2e5 +5;
const int LG = 25;
//const int INF = int(1e9);
//const li INF64 = li(1e18);
 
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


ll a[MX];
// brute force 2^n
void brute(vector<ll>& rep,vector <ll> v,ll j,ll m,ll k){
	if(j == 0){
		rep.pb(k%m);rep.pb((k+v[0])%m);return;
	}
	else{
		brute(rep,v,j-1,m,(k+v[j])%m);
		brute(rep,v,j-1,m,k);
	}
}

int main(){
    ll n,m; cin >> n >> m;
   	f(i,0,n) cin >> a[i];
   	vector <ll> v1,v2;
   	for(int i = 0 ; i< n/2;i++) v1.pb(a[i]);
   	for(int i = n/2; i< n; i++) v2.pb(a[i]);

  	if(n == 1){
    	cout << a[0] % m << endl; return 0;
    }
  
   	vector <ll> rep1,rep2;
   	brute(rep1,v1,v1.size()-1,m,0);	
   	brute(rep2,v2,v2.size()-1,m,0);
   	sor(rep1);sor(rep2);
  	ll ans = 0 ;
  	// meet in the middle
   	for(int i = 0 ;  i< rep1.size(); i++){
   		ll val = m-rep1[i];
   		auto it = lower_bound(rep2.begin(),rep2.end(),val);
   		if(it == rep2.begin()) continue;
      	it--;
   		ans = max(ans,rep1[i] + *it);
   	}
   	cout << ans << endl;
   	/*f(i,0,rep1.size()) cout << rep1[i] << " ";
   	cout << endl;
   	f(i,0,rep2.size()) cout << rep2[i] << " ";
   	cout << endl;*/
}


