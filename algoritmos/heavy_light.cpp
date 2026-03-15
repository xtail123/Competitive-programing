//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
#include <ext/pb_ds/detail/standard_policies.hpp>
#define pi acos(-1);
#define fs first
#define sc second
#define pb push_back
#define mp make_pair
#define f(i,a,b) for( int i = a; i < b ; i++ ) 
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
//#define inf 1LL<<62
typedef long long ll;
typedef double ld;
using namespace std;
const ll inf=1e10;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const ll MAX_N = 1e5+5;
#define TRACE
#ifdef TRACE
#define trace(...) __f(#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f(const char* name, Arg1&& arg1) {
  cout << name << " : " << arg1 << endl;}
 
template <typename Arg1, typename... Args>
void __f(const char* names, Arg1&& arg1, Args&&... args) {
  const char* comma = strchr(names + 1, ',');
  cout.write(names, comma - names) << " : " << arg1<<" | ";
  __f(comma+1, args...);}
#else
#define trace(...)
#endif
//---------------------------
vector <ll> v[MAX_N];
ll cur_pos;
ll n;
ll val[MAX_N];//valores de los nodos;
ll tree[4*MAX_N];
ll arr[MAX_N];
ll pos[MAX_N];
ll d[MAX_N];
ll p[MAX_N];
ll head[MAX_N];
ll vis[MAX_N];
ll heavy[MAX_N];
ll hijos[MAX_N];
//creacion de los caminos heavy y light
int dfs1(int u, int par, int depth){
    p[u] = par;
    d[u] = depth;
    hijos[u] = 1;
    for (auto c : v[u]) if (c != p[u]) {
    hijos[u] += dfs1(c, u, depth+1);
    }
    return hijos[u];
}
void dfs(ll u){
    ll maxi=-inf;
    for(int c : v[u]){
        if(c!=p[u]){
            if(hijos[c]>maxi){
                maxi=hijos[c];
                heavy[u]=c;
            }  
            dfs(c);
        }
    }

}
int decompose(int u, int h) {
    head[u] = h, pos[u] = cur_pos++;
    if (heavy[u] != -1)
        decompose(heavy[u], h);
    for (int c : v[u]) {
        if (c != p[u] && c != heavy[u])
            decompose(c, c);
    }
}
//caminos completos

void build(ll v,ll tl,ll tr){
    if(tl==tr){
        tree[v]=val[arr[tl]];
    }
    else{
        ll tm=(tl+tr)/2;
        build(2*v,tl,tm);
        build(2*v+1,tm+1,tr);
        tree[v]=max(tree[2*v],tree[2*v+1]);
    }
    //listo 
}
void update(ll v,ll tl,ll tr,ll l,ll r,ll vl){
    if(l>r) return;
    if(tl==l && tr==r) {
        tree[v]+=vl;
    }
    else{
        ll tm=(tl+tr)/2;
        update(2*v,tl,tm,l,min(r,tm),vl);
        update(2*v+1,tm + 1,tr,max(l,tm+1),r,vl);  
        tree[v]=max(tree[2*v],tree[2*v+1]);
        //listo
    }   


}
ll query(ll v, ll tl, ll tr, ll l, ll r) {
    //cout<<"hola";
    if (l > r) return -inf;
    if (tl == l && tr == r){
      return tree[v];
    } 
    //push(v);
    ll tm=(tl+tr)/2;
    return max(query(2*v, tl, tm, l, min(r, tm)),query(2*v+1, tm + 1, tr, max(l, tm+ 1), r));
}

ll query_path(ll a, ll b) {
    ll res = 0;
    for (; head[a] != head[b]; b = p[head[b]]) {
        if (d[head[a]] > d[head[b]]) swap(a, b);
        ll heavy_path_max = query(1,0,n-1,pos[head[b]], pos[b]);
        res = max(res, heavy_path_max);
    }
    if (d[a] > d[b]) swap(a, b);
    ll last_heavy_path_max = query(1,0,n-1,pos[a], pos[b]);
    res = max(res, last_heavy_path_max);
    return res;
}




int main(){
    fastio;
    cin>>n;
    f(i,0,n-1){
        ll a,b;
        cin>>a>>b;
        v[a].pb(b);
        v[b].pb(a);
    }
    memset(heavy,-1,sizeof(heavy));
    dfs1(1,-1,0);
    dfs(1);
    decompose(1,0);
    f(i,1,n+1){
        arr[pos[i]]=i;
    }
    build(1,0,n-1);
    ll tc;
    cin>>tc;
    while(tc--){
        ll l,r;char c;
        cin>>c>>l>>r;
        //trace(c,l,r);
        if(c=='I'){
            //para ubicar la pos en el segment tree
            update(1,0,n-1,pos[l],pos[l],r);            
        }
        else{
            //no restar -1 camino de nodods
            cout<<query_path(l,r)<<endl;
        }
    }
    //gaaa

}

