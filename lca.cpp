#include<bits/stdc++.h>
#define pi acos(-1);
#define fs first
#define sc second
#define pb push_back
#define mp make_pair
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
#define inf 1LL<<62
typedef long long ll;
using namespace std;
const ll mod=1e9+7;
const ll N=1e5+6;
 
vector <ll> adj[10005];
const ll LG=20;//log(n);
ll p[10005][LG];
ll n;
ll padre[1005];
ll d[1005];

void dfs(ll u ,ll v ){
    for(auto xd : adj[u]){
        if(xd == v) continue;
        padre[xd] = u;
        d[xd] = d[u]+1;
        dfs(xd,u);
    }
}
void build(){
    p[0][0]=-1;
    for(int i=1;i<n;i++){
        p[i][0]=padre[i];
    }
    for(int j=1;j<LG;j++){
        for(int u=0;u<n;u++){
            if(p[u][j-1] !=-1){
                p[u][j]=p[p[u][j-1]][j-1];
            }
        }
    }
}

ll lca(ll a,ll b){
    if(d[a]>d[b]) swap(a,b);//mas profundo
    for(int j=LG-1;j>=0;j--){
        if(d[b]-(1<<j)>=d[a]) b=p[b][j];
    }
    if(a==b) return a;
    for(int j=LG-1;j>=0;j--){
        if(p[a][j]!=p[b][j]) a=p[a][j],p[b][j];
    }
    return p[a][0];

}
//falta llenar con dfs para p[u][0];
//y falta determinar la profundidad;

 
int main(){
    fastio;
    ll casos;
    cin>>casos;
    ll cont=1;
    while(casos--){
        //ll n;
        cin>>n;
        for(int i=0;i<n;i++){
            ll num;
            cin>>num;
            for(int j=0;j<num;j++){
                ll a;
                cin>>a;
                adj[i].pb(a-1);
                //v[a].pb(i+1);
            }
        }
        dfs(0,-1);
        build();        
        //for(int j=1;j<=n;j++) cout<<padre[j]<<endl;
        //cout<<d[7]<<" "<<d[3]<<endl;
        ll m;
        cin>>m;
        cout<<"Case "<<cont<<":"<<endl;
        for(int i=0;i<m;i++){
            ll a,b;
            cin>>a>>b;
            cout<<lca(a-1,b-1)+1<<endl;
        }
        for(int i=0;i<n;i++){
            adj[i].clear();
        }
        memset(d,0,sizeof(d));
        memset(padre,0,sizeof(padre));
        cont++;
 
    }
 
} 