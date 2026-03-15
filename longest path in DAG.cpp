//nani?
#include<bits/stdc++.h>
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
const ll inf=1e9;
const ll MOD=1e9+7;
// ac cmtr;
const ll MAX_N = 1e5;
#define TRACE
#ifdef TRACE
#define trace(...) __f(#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f(const char* name, Arg1&& arg1) {
  cerr << name << " : " << arg1 << endl;}
 
template <typename Arg1, typename... Args>
void __f(const char* names, Arg1&& arg1, Args&&... args) {
  const char* comma = strchr(names + 1, ',');
  cerr.write(names, comma - names) << " : " << arg1<<" | ";
  __f(comma+1, args...);}
#else
#define trace(...)
#endif
//---------------------------

vector <ll> v[100005];
ll vis[100005];
ll dis[100005];
ll in_degree[100005];
    
void dfs(ll ini){
  	vis[ini]=1;
    f(i,0,v[ini].size()){
        ll vecino=v[ini][i];
        dis[vecino]=max(dis[vecino],dis[ini]+1);
        in_degree[vecino]--;
        if(in_degree[vecino]==0){
            dfs(vecino);
        }
    }
}


int main(){
    fastio;
    ll n,m;
    cin>>n>>m;
    f(i,0,m){
        ll a,b;
        cin>>a>>b;
        v[a].pb(b);
        ++in_degree[b];
    }
    f(i,1,n+1){
        if(!vis[i] && in_degree[i]==0) dfs(i);
    }
    ll ans=-1;
    f(i,1,n+1){
        ans=max(ans,dis[i]);
    }   
    cout<<ans<<endl;



    return 0;
}   

