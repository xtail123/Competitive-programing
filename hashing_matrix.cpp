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

unsigned long long ha[1005][1005],hb[1005][1005];
char a[1005][1005],b[1005][1005];
unsigned long long p = 3, q = 5;

int main() {
    fastio;
    ll tc; cin >> tc;
    while(tc--){
        ll n,m,x,y ; cin >> n >> m; 
        f(i,1,n+1) f(j,1,m+1) cin >> a[i][j];
        cin >> x >> y;
        f(i,1,x+1) f(j,1,y+1) cin >> b[i][j];
        unsigned long long pot1=1,pot2=1;
        f(i,1,x+1) pot1*=q;
        f(i,1,y+1) pot2*=p; 
        for(int i = 1 ; i <= x; i++){
            for(int j = 1; j <= y; j++){
                hb[i][j] = (b[i][j]-'a'+1)+hb[i-1][j]*q+hb[i][j-1]*p-hb[i-1][j-1]*p*q;
            }
        }
        unsigned long long rep = hb[x][y];
        for(int i = 1 ; i <= n; i++){
            for(int j = 1; j <= m; j++){
                ha[i][j] = (a[i][j]-'a'+1)+ha[i-1][j]*q+ha[i][j-1]*p-ha[i-1][j-1]*p*q;
            }
        }
        ll ans = 0 ;
        for(int i = 1 ; i <= n; i++){
            for(int j = 1; j <= m; j++){
                if(i >= x && j >= y){
                    unsigned long long cur = ha[i][j] - ha[i-x][j]*pot1 - ha[i][j-y]*pot2 +ha[i-x][j-y]*pot2*pot1;
                    if(cur == rep) ans++;   
                }
            }
        }
        cout << ans << endl;
    }


} 