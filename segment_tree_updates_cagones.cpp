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

ll t[MX];
ll a[MX];

// cuando piden updates como [l,r] - > cambiar a[i] = sqrt(a[i]);
// el update los hace en nlog pero si tienes una condicion que haga que hasta 
//cierto valor se haga update si entra en tiempo
//en este caso al hacer raiz llegas a 1 y la suma de unos es tu condicion de parada
ll op(ll a,ll b) {return a+b;}
void build(ll v,ll tl, ll tr){
    if(tl == tr){
        t[v] = a[tl];
        return;
    }
    ll tm = (tl + tr)>> 1;
    build(2*v,tl,tm);
    build(2*v+1,tm+1,tr);
    t[v] = op(t[2*v] ,t[2*v+1]);
}
ll query(ll v,ll tl,ll tr,ll l ,ll r){
    if(tr < l || r < tl) return 0;
    if(l <= tl && tr <= r){
        return t[v];
    }
    else{
        ll tm = (tl+tr) >> 1;
        return op(query(2*v,tl,tm,l,r),query(2*v+1,tm+1,tr,l,r)); 
    }
}
void update(ll v,ll tl,ll tr,ll l ,ll r){
    if(tr < l || r < tl) return;
    ll suma = tr-tl+1;
    if(t[v] == suma) return;
    if(tl == tr){
        t[v] = sqrt(t[v]);
    }
    else{
        ll tm = (tl+tr) >> 1;
        update(2*v,tl,tm,l,r);
        update(2*v+1,tm+1,tr,l,r);
        t[v] = op(t[2*v],t[2*v+1]); 
    }
}

int main(){
    fastio;
    ll n,cnt = 1;
    while(scanf("%lld",&n) != EOF){
        printf("Case #%lld:\n",cnt);
        f(i,0,n) scanf("%lld",&a[i]);
        build(1,0,n-1);
        ll q; scanf("%lld",&q);
        while(q--){
            ll ty,a,b; scanf("%lld%lld%lld",&ty,&a,&b);
            a--;b--;
            if(a > b) swap(a,b);
            if(ty){
                printf("%lld\n",query(1,0,n-1,a,b));
            }
            else{
                update(1,0,n-1,a,b);
            }
        }
        /*f(i,0,4*n){
            t[i] = 0;
        } */       
        cnt++;
        printf("\n");
    }
    
}