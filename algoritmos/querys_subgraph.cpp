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
typedef long double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e18+7;
const ll MOD=1e9+7;
const ll mod=1e9;
// ac cmtr;
const int MX = 1e6+5;
const int LG = 25;
//const int INF = int(1e9);
//const li INF64 = li(1e18);
 
typedef tree<pair <ll,pair <ll,ll> >,null_type,less<pair <ll,pair <ll,ll> > >,rb_tree_tag,tree_order_statistics_node_update>ordered_set; 
 
#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
//---------------------------
ll pos[MX],s[MX];
ll cnt;
ld t[MX];
int in[MX],out[MX];
vector <ll> adj[MX];

void dfs(ll u,ll v = -1){
    ll ret = 1;
    in[u] = ++cnt;
    for(auto xd : adj[u]){
        if(xd == v) continue;
        dfs(xd,u);
    }
  	out[u] = cnt;
    //return s[u] = ret;
}
void build(ll v,ll tl ,ll tr){
    if(tl == tr){
        t[v] = 0.00;
    }
    else{
        ll tm = (tl+tr) >> 1;
        build(2*v,tl,tm);
        build(2*v+1,tm+1,tr);
        t[v] = t[2*v]+t[2*v+1];
    }

}
void update(ll v,ll tl, ll tr,ll l ,ll r,ld val){
    if(tr <l || r < tl) return;
    if(l <= tl && tr <= r){
        t[v] = log10(val);
    }
    else{
        ll tm = (tl+tr) >> 1;
        update(2*v,tl,tm,l,r,val);
        update(2*v+1,tm+1,tr,l,r,val);
        t[v] = t[2*v]+t[2*v+1];
    }
}
ld query(ll v,ll tl, ll tr,ll l ,ll r){
    if(tr <l || r < tl) return 0.00;
    if(l <= tl && tr <= r){
        return (ld)t[v];
    }
    else{
        ll tm = (tl+tr) >> 1;
        return (ld)(query(2*v,tl,tm,l,r)+query(2*v+1,tm+1,tr,l,r));
    }
}
 


int main(){
    fastio;
    ll n,q; cin >> n;
    f(i,0,n-1){
        ll a,b; cin >> a >> b;
        //a--;b--;
        adj[a].pb(b);
        adj[b].pb(a);
    }
  	//cout << exp(20.0499212837)<<endl;
    //build(1,0,n-1);
  	//trace(pos[0]);
    dfs(1,-1);
    cin >> q;
    while(q--){
        ll ty,a, b;
        cin >> ty >> a >> b;    
        if(ty == 1){
          	//a--;
            update(1,1,n,in[a],in[a],b);
        }
        else{
          	//a--;b--;
          	ld l = query(1,1,n,in[a],out[a]);
            ld r = query(1,1,n,in[b],out[b]);
          	ld res = l-r;
          	if(res > 9.00 ) res = 9.00;
          	cout << fixed << setprecision(12)<< pow(10.00,res) << endl;
         	//cout << exp(rep) << endl;
          	//ld ans = exp2(mx(log2(1e-9),mini(p1-p2,log2(1e9))));
          	//cout << ans << endl;
        }

    }





}
