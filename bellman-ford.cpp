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
typedef int ll;
typedef double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e9+7;
const ll INF = 1e18+7;
const ll MOD=1e9+7;
const ll mod=1e9+7;
// ac cmtr;
const int MX = 1000;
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
struct edge{
    ll a,b,t;
};
ll n;
ll dp[MX],val[MX];

int main() {
    fastio;
    int cnt = 1;
    while(cin >> n){
        vector <edge> e;
        f(i,1,n+1) cin >> val[i];
        ll m; cin >> m;
        f(i,0,m){
            ll a,b; cin >> a >> b;
            e.pb({a,b,(val[b]-val[a])*(val[b]-val[a])*(val[b]-val[a])});
        }
        f(i,0,n+1) dp[i] = inf;
        //dp[i] = 0 es que empiezo de i;
        dp[1] = 0;
        for (int i=0; i<n-1; ++i)
            for (int j=0; j<m; ++j)
                if (dp[e[j].b] > (dp[e[j].a] + e[j].t) && dp[e[j].a] != inf)
                    dp[e[j].b] = dp[e[j].a] + e[j].t;
        //reviso los que pertenecen a un ciclo negativo
        for(int j = 0; j < m; j++){
            if (dp[e[j].b] > (dp[e[j].a] + e[j].t) && dp[e[j].a] != inf){
                    dp[e[j].b] = -inf;
            }
        }

        //encontrar si existe un ciclo negativo
        /*f(i,0,n) dp[i] = inf;
        for (int i=0; i<n-1; ++i)
            for (int j=0; j<m; ++j)
                if (dp[e[j].b] > dp[e[j].a] + e[j].t)
                    dp[e[j].b] = dp[e[j].a] + e[j].t;

        bool cycle = 0;
        for(int j = 0; j < m; j++){
            if (dp[e[j].b] > dp[e[j].a] + e[j].t){
                    dp[e[j].b] = dp[e[j].a] + e[j].t;
                    cycle = 1;
            }
        }*/
        ll q; cin >> q;
      	cout << "Set #"<<cnt << endl;
        while(q--){
            ll p ; cin >> p;
            if(dp[p] < 3 || dp[p] == inf) cout << "?" << endl;
            else cout << dp[p] << endl;
            //cout << dp[p] << endl;
        }
        cnt++;
        


    }

} 