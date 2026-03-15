//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
 
#define fs first
#define sc second
#define pb push_back
#define f(i,a,b) for( int i = a; i < b ; i++ )
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
typedef long long ll;
typedef double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e18+7;
const ll INF = 1e18+7;
const ll mod=1e9+7;
// ac cmtr;
const int MX = 1e5 +5;
 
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
 
int acum[3005][3005];
ll x[1005],y[1005];
ll n,m;
// tenemos el rectangulo (a,b) -> (c,d)
// mapeamos en x -> a,c,c+1
// mapeamos en y -> b,d,d+1
// esto por que en el rectangulo aditivo + : (a,b),(c+1,d+1); - : (a,d+1),(c+1,b)

bool check(ll t){
	map <ll,ll> mx,my;
	// en este problema se tienen limites
  	mx[1]++;my[1]++;mx[n]++;my[n]++;
  	//para areas: otro mapa para guardar los valores reales y calcular areas
	f(i,0,m){
		mx[max(1LL,x[i] - t)]++;mx[min(n,x[i] + t)]++;mx[min(n,x[i] + t+1)]++;
		my[max(1LL,y[i]-t)]++;my[min(n,y[i]+t)]++;my[min(n,y[i]+t+1)]++;
	}
	//compresion
	ll cnt1 = 1;
	for(auto xd: mx) mx[xd.fs] = cnt1++;
	ll cnt2 = 1;
	for(auto xd: my) my[xd.fs] = cnt2++;
  	ll a,b,c,d;
  	// aqui hacemos el trick de trabla aditiva
	f(i,0,m){
		a = mx[max(1LL,x[i] - t)]; b = my[max(1LL,y[i]-t)];
		c = mx[min(n,x[i] + t)]; d = my[min(n,y[i]+t)];
      	acum[a][b]++;
		acum[c+1][d+1]++;
		acum[a][d+1]--;
		acum[c+1][b]--;
	}
  	ll lx = mx[n],ly = my[n];
  	bool ans = true;
  	// sumamos todo
  	for(int i = 1; i<= lx;i++){
		for(int j = 1; j<= ly;j++){
			acum[i][j] += acum[i][j-1] + acum[i-1][j] - acum[i-1][j-1];
			if(acum[i][j] == 0) ans = false;
		}
	}	
	//limpiamos
  	for(int i = 1; i<=lx+5;i++) for(int j = 1; j<=ly+5; j++) acum[i][j] = 0;
	return ans;
}
 
int main(){
    fastio;
    cin >> n >> m;
    f(i,0,m){
      	cin >> x[i] >> y[i];
    }
  	ll ini = -1, fin = n+1;
    while((fin - ini) > 1){
    	ll mid = (ini + fin )>> 1;
    	if(check(mid)) fin = mid;
    	else ini = mid;
    }
  	cout << ini+1 << endl;
	
}