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
const int inf=1e7;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MAX_N = 1e5+5;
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
 
int val[MAX_N];
int n, gid;
int rt[1<<17], p[1<<17], id[1<<17], d[1<<17], tsz[1<<17], tree[1<<18],arr[1<<17];
pair <int,int> edge[1<<17];
vector <int> adj[1<<17];
map <pair <int ,int>,int> mapa;
 
// segment tree
inline int solve(int a,int b){
    return max(a,b);
}
inline void build(int v,int tl,int tr){
    if(tl==tr){
        tree[v]=val[arr[tl]];
        return;
    }
    else{
        int tm=(tl+tr)/2;
        build(2*v,tl,tm);
        build(2*v+1,tm+1,tr);
        tree[v]=solve(tree[2*v],tree[2*v+1]);
    }
    //listo
}
void update(int v,int tl,int tr,int l,int r,int vl){
    if(tr < l or tl > r) return;
    if(l<= tl && tr <= r) {
        //update
        tree[v] = vl;
        return;
    }
// else{
    int tm=(tl+tr)/2;
    update(2*v,tl,tm,l,r,vl);
    update(2*v+1,tm + 1, tr,l,r,vl);  
    tree[v]=solve(tree[2*v],tree[2*v+1]);
    //listo
// }  
 
 
}
int query(int v, int tl, int tr, int l, int r) {
    //cout<<"hola";
    // if (l > r) return inf;
    if(tr < l or tl > r) return -inf;
    if (l <= tl and tr <= r){
      return tree[v];
    }
    //push(v);
    int tm=(tl+tr)/2;
    return solve(query(2*v, tl, tm, l, r),query(2*v+1, tm + 1, tr, l, r));
}
 
// fin segment tree
inline void dfs(ll u, ll pp, ll depth){
    d[u]=depth, p[u]=pp, tsz[u]=1;
    for(auto xd: adj[u]) if(xd!=pp)
        dfs(xd, u, depth+1), tsz[u]+=tsz[xd];
}
 
inline void go(ll u, ll root){
    rt[u]=root, id[u]=gid++;
    ll w=-1, bc=0;
    for(auto xd: adj[u]) if(xd!=p[u] and tsz[xd] > w) w=tsz[xd], bc=xd;
    if(bc) go(bc, root);
    for(auto xd: adj[u]) if(xd!=p[u] and xd!=bc) go(xd, xd);
}
 
inline void Que(ll a, ll b){
    int ans=-inf;
    while(rt[a] != rt[b]){
        if(d[rt[a]] > d[rt[b]]) swap(a, b);
        //trace(id[rt[b]],id[b]);
        ans=solve(ans, query(1,0,n-1,id[rt[b]]+1, id[b]));
        //cout 
        ans = max(ans , val[rt[b]]);
        b=p[rt[b]];
    }
    if(d[a] > d[b]) swap(a, b);
   //trace(id[a],id[b]);
    ans=solve(ans, query(1,0,n-1,id[a]+1, id[b]));
    //cout<<ans<<endl;
    printf("%d\n",ans);
    //ans==INF? cout<<"-1\n": cout<<ans+1<<"\n";
}
int main(){
    fastio;
    int tc;
    scanf("%d",&tc);
    //cin>>tc;
    int cont=1;
    while(tc--){
        
        //int n;
        //cin>>n;
        scanf("%d",&n);
        //f(i,1,n+1) {scanf("%d ",&val[i]);}
        f(i,0,n-1){
            int a,b,c;
            //cin>>a>>b>>c;
            scanf("%d %d %d",&a,&b,&c);
            //a++;b++;
            adj[a].pb(b);
            adj[b].pb(a);
            mapa[mp(min(a,b),max(a,b))] = c;
            edge[i]=mp(min(a,b),max(a,b));
        }
        dfs(1, -1, 0);
        go(1, 0);
        val[1]=0;
        f(i,2,n+1){
            val[i] = mapa[mp(min(i,p[i]),max(i,p[i]))];
        }
        f(i,1,n+1) arr[id[i]]=i;
        build(1,0,n-1);
        //char casos;
        while(1){
            char s[100];
			scanf("%s", s);
            int t,x;
            if(s[0]=='D') break;
            scanf("%d %d",&t,&x);
            //cin>>t>>x;
            if(s[0]=='Q'){
                Que(t,x);
            }
            else{
                pair <int,int> bus = edge[t-1];
                int k1;
                if(p[bus.fs]==bus.sc) k1 = bus.fs;
                else k1 = bus.sc;
                //trace(k1);
                //mapa[mp(min(k1,p[k1]),max(k1,p[k1]))] = x;
                //necesario no olvidar
                val[k1] = x; 
                update(1,0,n-1,id[k1],id[k1],x);
            }
            
        }
        cont++;
        gid=0;
        memset(rt,0,sizeof(rt));
        memset(d,0,sizeof(d));
        memset(tsz,0,sizeof(tsz));
        memset(p,0,sizeof(p));
        memset(id,0,sizeof(id));
        memset(tree,0,sizeof(tree));
        memset(val,0,sizeof(val));
        memset(arr,0,sizeof(arr));
        f(i,0,n+1){
            adj[i].clear();
            edge[i].fs=0;
            edge[i].sc=0;
        }
        mapa.clear();
     }
 
}