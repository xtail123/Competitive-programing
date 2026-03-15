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
ll dp[MX];
//dp[n] = inf;

ll solve(ll n){
  	//if(n == 0) return 0;
  	if(dp[n] != 0 && dp[n] != inf) return dp[n];
    if(n<10) {
    	dp[n] = 1;
      	return dp[n];
    }
    ll aux = n;
    vector <ll> num;
    while(aux>0){
        ll p = aux%10;
        aux/=10;
        num.pb(p);
    }
  	/*f(i,0,num.size()){
    	cout<<num[i]<<" ";
    }
  	cout<<endl;*/
    f(i,0,num.size()){
      	//if(num[i] == 0) 
      	//cout<<dp[n-num[i]]<<" "<<n-num[i]<<endl;
        if(num[i] != 0 && dp[n-num[i]] == inf) {dp[n-num[i]] = solve(n-num[i]);}
        dp[n] = min(dp[n],dp[n-num[i]]+1);
    }
	return dp[n];

}

int main(){
    fastio;
    ll n;
    cin>>n;
  	f(i,0,n+1){
    	dp[i] = inf;
    }
  	dp[0] = 0;
  	//dp[n] = inf;
  	//solve(n);
  	//cout<<ans<<endl;
    cout<<solve(n)<<endl;


}




