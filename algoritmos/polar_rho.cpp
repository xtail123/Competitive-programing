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
typedef double ld;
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
 
ll gcd(ll a, ll b){return a?gcd(b%a,a):b;}
ll mulmod(ll a, ll b, ll m) {
	ll r=a*b-(ll)((long double)a*b/m+.5)*m;
	return r<0?r+m:r;
}
ll expmod(ll b, ll e, ll m){
	if(!e)return 1;
	ll q=expmod(b,e/2,m);q=mulmod(q,q,m);
	return e&1?mulmod(b,q,m):q;
}
bool is_prime_prob(ll n, int a){
	if(n==a)return true;
	ll s=0,d=n-1;
	while(d%2==0)s++,d/=2;
	ll x=expmod(a,d,n);
	if((x==1)||(x+1==n))return true;
	f(_,0,s-1){
		x=mulmod(x,x,n);
		if(x==1)return false;
		if(x+1==n)return true;
	}
	return false;
}
bool rabin(ll n){ // true iff n is prime
	if(n==1)return false;
	int ar[]={2,3,5,7,11,13,17,19,23};
	f(i,0,9)if(!is_prime_prob(n,ar[i]))return false;
	return true;
}
 
// optimized version: replace rho and fact with the following:
const int MAXP=1e6+1; // sieve size
int sv[MAXP]; // sieve
ll add(ll a, ll b, ll m){return (a+=b)<m?a:a-m;}
ll rho(ll n){
	static ll s[MAXP];
	while(1){
		ll x=rand()%n,y=x,c=rand()%n;
		ll *px=s,*py=s,v=0,p=1;
		while(1){
			*py++=y=add(mulmod(y,y,n),c,n);
			*py++=y=add(mulmod(y,y,n),c,n);
			if((x=*px++)==y)break;
			ll t=p;
			p=mulmod(p,abs(y-x),n);
			if(!p)return gcd(t,n);
			if(++v==26){
				if((p=gcd(p,n))>1&&p<n)return p;
				v=0;
			}
		}
		if(v&&(p=gcd(p,n))>1&&p<n)return p;
	}
}
void init_sv(){
	f(i,2,MAXP)if(!sv[i])for(ll j=i;j<MAXP;j+=i)sv[j]=i;
}
void fact(ll n, map<ll,int>& f){ // call init_sv first!!!
	for(auto&& p:f){
		while(n%p.fs==0){
			p.sc++;
			n/=p.fs;
		}
	}
	if(n<MAXP)while(n>1)f[sv[n]]++,n/=sv[n];
	else if(rabin(n))f[n]++;
	else {ll q=rho(n);fact(q,f);fact(n/q,f);}
}
// fin polar rho
ll bp(ll a,ll ex){
	if(ex == 0) return 1LL;
	ll aux = bp(a,ex/2);
	if(ex&1) return a*aux*aux;
	return aux*aux;
} 
ll bpm(ll a,ll ex,ll m){
	if(ex == 0) return 1LL;
	ll aux = bpm(a,ex/2,m)%m;
	if(ex&1) return mulmod(a,mulmod(aux,aux,m),m);
	return mulmod(aux,aux,m);
} 
vector <ll> op(vector <ll> v,vector <ll> g){
	vector <ll> ans;
	for(int i = 0 ; i< g.size();i++){
		for(int j = 0 ; j < v.size();j++){
			ans.pb(v[j]*g[i]);
		}
	}
	return ans;
}
 
int main() {
    fastio;
    ll a,m; cin >> a >> m;
  	//if(a == 1) {cout << 1 << endl;return 0;}
    if( __gcd(a,m) != 1) {cout << "Maradona e muito mais grande que o Pele" << endl;return 0;}
 
    init_sv();
    map <ll,int> res;
    fact(m,res);
    ll ans = 1;
    vector <ll> pos = {1};
    for(auto xd : res){
    	ans *= (bp(xd.fs,xd.sc-1) * (xd.fs-1));
    }
    res.clear();
    fact(ans,res);
    for(auto xd : res){
    	vector <ll> cur;
    	for(int i = 0 ; i<= xd.sc;i++){
    		cur.pb(bp(xd.fs,i));
    	}
    	pos = op(pos,cur);
    	//ans *= (bp(xd.fs,xd.sc-1) * (xd.fs-1));
    }	
    sor(pos);
  	//f(i,0,pos.size()) trace(pos[i]);
    f(i,0,pos.size()){
    	if(bpm(a,pos[i],m) == 1) {cout << pos[i] << endl;return 0;}
    }
 	cout << "Maradona e muito mais grande que o Pele" << endl;
 
}
