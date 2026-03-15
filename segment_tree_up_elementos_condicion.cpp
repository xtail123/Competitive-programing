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
const ll inf=1e9+7;
const ll INF = 1e18+7;
const ll mod=998244353;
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
 
// el update es facil si se cumplen una condicion en todos los elementos
// los numeros toman max log(n) en llegar a su condicion 
// se aplica el update de abajo

ll lazy[4*MX]; 
ll a[MX];
struct ga{
	ll suma;bool c;
}t[4*MX];
ll lowbit(ll n){return n & -n;}
bool check(ll n){
	if(n == lowbit(n)) return 1;
	else return 0;
}
ga op(ga a,ga b){
	ga ans;
	if(a.c == 1 && b.c == 1) ans.c = 1;
	else ans.c = 0;
	ans.suma = (a.suma + b.suma)%mod;
	return ans;
}
void push(ll v){
	if(lazy[v] > 1){
		lazy[2*v] = (lazy[2*v] * lazy[v])%mod;
		lazy[2*v+1] = (lazy[2*v+1] * lazy[v])%mod; 
		t[2*v].suma = (t[2*v].suma * lazy[v])%mod;
		t[2*v+1].suma = (t[2*v+1].suma * lazy[v])%mod; 
		lazy[v] = 1;
	}
} 
void build(ll v,ll tl ,ll tr){
	if(tl == tr){
    	bool xd = check(a[tl]);
      	t[v] = {a[tl],xd};
    }
	else{
		ll tm = (tl+tr)>>1;
		build(2*v,tl,tm);
		build(2*v+1,tm+1,tr);
		t[v] = op(t[2*v],t[2*v+1]);
	}
}
void update(ll v,ll tl,ll tr,ll l,ll r){
	if(tr < l || tl > r) return;
	// con esto updateas todos los elementos hasta que cumplan una condicion
	// si entra quiere decir que todos los elementos no cumplen
	if(tl == tr){
		if(t[v].c) t[v].suma = (t[v].suma*2)%mod;
		else{
			t[v].suma = (t[v].suma + lowbit(t[v].suma));
			if(check(t[v].suma)) t[v].c = 1;
		}	
		return;
	}
	// vemos si cumplen todos los elementos
	if(l <=tl && tr <= r){
		if(t[v].c){
			//si cumplen todos
			t[v].suma = (2*t[v].suma)%mod;
			lazy[v] = (2*lazy[v])%mod;
			return;
		}
	}	
	push(v);
	ll tm = (tl+tr) >> 1;
	update(2*v,tl,tm,l,r);
	update(2*v+1,tm+1,tr,l,r);
	t[v] = op(t[2*v],t[2*v+1]);

}
ll query(ll v,ll tl, ll tr,ll l ,ll r){
	if(tr < l || tl > r) return 0;
	if(l <=tl && tr <= r) return t[v].suma%mod;
	else{
		push(v);
		ll tm = (tl+tr) >> 1;
		return (query(2*v,tl,tm,l,r) + query(2*v+1,tm+1,tr,l,r))%mod;
	}
}


int main(){
    fastio;
    ll tc;cin >> tc;
    while(tc--){
    	ll n;cin >> n;
    	f(i,0,n) cin >> a[i];
    	ll q; cin >> q;
    	f(i,0,4*n) lazy[i] = 1LL,t[i].suma = 0LL,t[i].c = 0LL;
  		build(1,0,n-1);
    	while(q--){
    		ll ty,l,r; cin >> ty >> l >> r;
    		l--;r--;
    		if(ty == 1){
    			update(1,0,n-1,l,r);
    		}
    		else{
    			cout << query(1,0,n-1,l,r) << endl;
    		}
    	}

    }
  
}