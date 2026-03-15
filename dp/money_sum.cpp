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
typedef long long ll;
typedef double ld;
using namespace std;
const ll inf=1e10+6;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MX = 1e6+5;
const int LG = 25;

#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
 
//---------------------------


ll a[MX];

int main(){
    fastio;
    ll n;
    cin>>n;
    f(i,0,n) cin>>a[i];
  	//f(i,0,n) cout<<a[i]<<endl;
 	sort(a,a+n);
    set <ll> s;
  	vector <ll> pos;
    s.insert(a[0]);
  	pos.pb(a[0]);
    f(i,1,n){
      	ll aux = pos.size();
      	for(int j = 0 ; j < aux;j++){
          	s.insert(pos[j]+a[i]);
          	pos.pb(pos[j]+a[i]);
        }
        if(!s.count(a[i])) {s.insert(a[i]);pos.pb(a[i]);}
    }
    cout<<s.size()<<endl;
    for(auto xd : s){
        cout<<xd<<" ";
    }
    cout<<endl;

}




