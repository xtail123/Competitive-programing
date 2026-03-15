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

int dp[100005][105];
int a[MX];
//dp[n] = inf;


int main(){
    fastio;
    int n,x;
    cin>>n>>x;
    f(i,0,n) cin>>a[i];
    if(a[0] == 0){
      f(i,0,x+2)
        dp[0][i] = 1;
    }    
    else{
        dp[0][a[0]] = 1;
    }
    for(int i = 1; i < n; i++){
        if(a[i] == 0){
            for(int j = 1; j <= x; j++){
                  if(j >= 1 && j<= x)dp[i][j] += dp[i-1][j];
                  dp[i][j] %=MOD;
                  if(j-1 >= 1 && j-1 <= x)dp[i][j] += dp[i-1][j-1];
                  dp[i][j] %=MOD;
                  if(j+1 >= 1 && j+1 <= x)dp[i][j] += dp[i-1][j+1];
                  dp[i][j] %=MOD;
          }
        }
        else{
                    int p= a[i];
                    if(p >= 1 && p<= x)dp[i][p] += dp[i-1][p];
                    dp[i][p] %=MOD;
                    if(p-1 >= 1 && p-1<= x)dp[i][p] += dp[i-1][p-1];
                    dp[i][p] %=MOD;
                    if(p+1 >= 1 && p+1<= x)dp[i][p] += dp[i-1][p+1];
                    dp[i][p] %=MOD;   
        }
    }
    int ans = 0;
    f(i,1,x+1){
        ans+= dp[n-1][i];
        ans%=MOD;
    }

    cout<<ans<<endl;

}
  




