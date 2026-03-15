//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
 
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
typedef long double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e10+6;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MX = 1e6+5;
const int LG = 25;
 
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update>ordered_set; 
 
#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
 
//---------------------------
  
int a[MX];
const int N = 1e7+5;
int composite[N];
vector <int> pr;
vector <ll> v;
ll lp[N];
ll cnt[N];
ll t[N];

void criba(){
    
    composite[0]=composite[1]=1;
    for(int i = 2;i<=10000000;i++){
        if(!composite[i]){
            pr.pb(i);
            lp[i] = i;
        }
        for(int j = 0;j < pr.size() && ((i * pr[j]) <= 10000000 );j++){
            composite[i*pr[j]] = 1;
            lp[i*pr[j]] = pr[j];
        }
    }
}

bool ok(ll n){
    for(int i = 0 ; i < pr.size();i++){
        ll aux = n,rep = 0;
        while(aux > 0){
            aux/=pr[i];
            rep+= aux;
        }
      	//trace(cnt[pr[i]],rep,pr[i]);
        if(cnt[pr[i]] > rep) return false;
    }
    return true;
}

int main(){
    fastio;
    ll n; cin >> n;
    f(i,0,n) {cin >> a[i];t[a[i]] += 1;}
    ll sum = 0;
    f(i,0,n) sum+= a[i];
    for(int i = N ; i>= 1 ; i--){
        t[i] += t[i+1];
    }
    criba();
    //f(i,10,26) trace(lp[i]);
  	//producto de factoriales -> a1!*a2!*a3! .... an!
  	//en cnt guardamos los exp de los fact.
  	for(int i = N -5 ; i >= 2; i--){
        cnt[lp[i]] += t[i];
        t[i/lp[i]] += t[i];
    }
  	//cout<<ok(1000)<<endl;
    ll ini = 0,fin = sum;
    while((fin-ini)>1){
        ll mid = (ini+fin)>>1;
        if(ok(mid)) fin = mid;
        else ini = mid;
    }
    cout<<fin<<endl;
 
 
}