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
const int MX = 1e6 +5;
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

const int N = 1e5;
int t[N + 1];
//void build(int n){ for (int i = 0; i <= n; i++) t[i] = 0; }
//indexado en 1 (en 0 tiene problemas)

void update(int i, int delta) {
    while (i < N) {
        t[i] += delta;
        i += (i & -i);
    }
}
int query(int i) {  
    int sum = 0;
    while (i > 0) {
        sum += t[i];
        i -= (i & -i);
    }
    return sum;
}
int main() {
    fastio;
    ll n; cin >> n;
    //para agregar los datos se tiene que updatear
    f(i,0,n){
        ll a; cin >> a;
        //trace(a); 
        update(i+1,a);
    }
    //suma en prefijos
    f(i,1,n+1) cout << query(i) << endl;
    //cout << query(4) - query(1) << endl;  
    

}