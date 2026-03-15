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
const int MX = 1e3 +5;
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

ll p[MX],d[MX];
vector <ll> adj[MX];
ll n;
struct edge{
    //u -> v (cap); rev = guarda el indicie de v -> u (0); 
    ll u,v,rev,cap;
}e[2*MX];
ll max_flow;

void bfs(ll s){
    while(1){
        // guardas 1061109567 en cada d > 1e9
        //funciona como el visitado
        memset(d, 0x3f , sizeof(d));
        //sink es 0
        d[0] = 0;
        queue <ll> q;
        q.push(s);
        while(!q.empty()){
            ll aux = q.front();
            q.pop();
            for(auto xd : adj[aux]){
                if(e[xd].cap  && d[e[xd].v] > 1e9){
                    d[e[xd].v] = d[aux] + 1;
                    p[e[xd].v] = xd;
                    q.push(e[xd].v);
                }
            }
        }
        // si no llego al source gg
        if(d[n-1] > 1e9) break;
        ll flow = 1e9,u = n-1;
        // path del flow 
        while(u){
            flow = min(flow,e[p[u]].cap);
            u = e[p[u]].u;
        }
        max_flow += flow;
        //actualiza en el reverso
        u = n-1;
        while(u){
            e[p[u]].cap -= flow;
            e[e[p[u]].rev].cap += flow;
            u = e[p[u]].u;
        }    
    }
    
    
}
    
int main() {
    fastio;
    ll m; cin >> n >> m;
    f(i,0,m){
        ll a,b,c; cin >> a >> b >> c;
        a--;b--;
        e[2*i] = {a,b,2*i+1,c};
        e[2*i+1] = {b,a,2*i,0};
        adj[a].pb(2*i);
        adj[b].pb(2*i+1);
    }
    bfs(0);
    cout << max_flow<< endl;

}