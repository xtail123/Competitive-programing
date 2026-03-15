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
 
vector <int> adj[MX];
int p[100005][LG];
int n,q;
int padre[MX],F[MX],d[MX],ID[MX],ans[MX];
int cnt[4*MX],val[MX],tin[MX],tout[MX];
int BLOCK,cur = 0;
struct query
{
    int l,r,ind,LCA;
}Q[MX];
map <int,int> mapa;
//unorder_map
void dfs(int u,int v = -1){
    
    tin[u] = ++cur; 
    ID[cur] = u;
    for(auto xd : adj[u]){
        if(xd==v) continue;
        padre[xd] = u;
        d[xd] = d[u] +1;
        dfs(xd,u);
    }
    tout[u] = ++cur;
    ID[cur] = u;    
}
void build(){
    p[0][0]=-1;
    for(int i=1;i<=n;i++){
        p[i][0]=padre[i];
    }
    for(int j=1;j<LG;j++){
        for(int u=0;u<=n;u++){
            if(p[u][j-1]!=-1) p[u][j]=p[p[u][j-1]][j-1];
        }
    }
}
 
int lca(int a,int b){
    if(d[a]>d[b]) swap(a,b);//mas profundo
    for(int j=LG-1;j>=0;j--){
        if(d[b]-(1<<j)>=d[a]) b=p[b][j];
    }
    if(a==b) return a;
    for(int j=LG-1;j>=0;j--){
        if(p[a][j]!=p[b][j]) a=p[a][j],b=p[b][j];
    }
    return p[a][0];
 
}
//o(1)
 
bool cmp(query f,query s)
{
    if((f.l/BLOCK)!=(s.l/BLOCK))
        return (f.l/BLOCK)<(s.l/BLOCK);
    else
        return f.r<s.r;
}
int res = 0;
void check(int x){
   
   if(F[x]){
        cnt[val[x]]--;
        if(cnt[val[x]] == 0) res--;
   }
   else {
        cnt[val[x]]++;
        if(cnt[val[x]] == 1) res++;
   }
   F[x] ^= 1;
}
void compute(){
   int curL = 1, curR = 0;
 
   for (int i = 0; i < q; i++){
      
      while (curL < Q[i].l) check(ID[curL++]);
      while (curL > Q[i].l) check(ID[--curL]);
      while (curR < Q[i].r) check(ID[++curR]);
      while (curR > Q[i].r) check(ID[curR--]);
 
      int u = ID[curL], v = ID[curR];
 
      if (Q[i].LCA != u && Q[i].LCA != v) check(Q[i].LCA);
      ans[Q[i].ind] = res;
      if (Q[i].LCA != u && Q[i].LCA != v) check(Q[i].LCA);
   }
} 
 
int main() {
 
    scanf("%d%d",&n,&q);
    f(i,1,n+1) scanf("%d",&val[i]);
    f(i,0,n-1){
        int a1,b;
        scanf("%d%d",&a1,&b);
        adj[a1].pb(b);
        adj[b].pb(a1);
    }
    set<int> s;
    f(i,1,n+1) s.insert(val[i]);
    int j = 1;
    for(auto xd : s) mapa[xd] = j++;
    f(i,1,n+1) val[i] = mapa[val[i]];
    dfs(1);
    build();
    BLOCK = sqrt(n);
    f(i,0,q){
        int u,v;
        scanf("%d%d",&u,&v);
        Q[i].LCA = lca(u, v);
        if (tin[u] > tin[v]) swap(u, v);
        if (Q[i].LCA == u) Q[i].l = tin[u], Q[i].r = tin[v];
        else Q[i].l = tout[u], Q[i].r = tin[v];
        Q[i].ind = i;
    }
    sort(Q,Q+q,cmp);
    compute();
    f(i,0,q)
        printf("%d\n",ans[i]);
    return 0;
} 