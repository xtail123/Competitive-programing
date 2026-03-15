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
typedef long double ld;
using namespace std;
using namespace __gnu_pbds;
//const ll inf=1e18+7;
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

ll n;
char s[50];
const int N = 1050;
ll t[N + 1][N + 1];
void clear(int n, int m) {
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            t[i][j] = 0;
        }
    }
}
//updatea (x,y) -> +k
void up(int i, int y, ll delta) {
    while (i <= N) {
        int j = y;
        while (j <= N) {
            t[i][j] += delta;
            j += (j & -j);
        }
        i += (i & -i);
    }
}
ll que(int i, int y) {
    ll ans = 0;
    while (i > 0) {
        int j = y;
        while (j > 0) {
            ans += t[i][j];
            j -= (j & -j);
        }
        i -= (i & -i);
    }
    return ans;
}
//update cuadrado
void update(int x1, int y1, int x2, int y2, ll delta) {
    up(x1, y1, delta);
    up(x2 + 1, y1, -delta);
    up(x1, y2 + 1, -delta);
    up(x2 + 1, y2 + 1, delta);
}
//retorna cuadradro suma
ll query(int x1, int y1, int x2, int y2) {
    return que(x2, y2) - que(x2, y1 - 1) - que(x1 - 1, y2) + que(x1 - 1, y1 - 1);
}

int main() {
    fastio;
    ll tc; scanf("%d",&tc);
    while(tc--){
        scanf("%d",&n);//cin >> n;
        clear(n,n);
        while(1){
            scanf("%s",s);
            if(s[0] == 'E') break;
            if(s[1] == 'E'){
                ll a,b,c; scanf("%d%d%d",&a,&b,&c);
              	ll r = c-query(a+1,b+1,a+1,b+1);
                up(a+1,b+1,r);// 1 index
            }
            else{
                ll a,b,c,d; scanf("%d%d%d%d",&a,&b,&c,&d);
                ll ans = query(a+1,b+1,c+1,d+1);
                printf("%d\n",ans);
                //cout << ans << endl;
            }

        }
    }
    

}