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


int a[MX];
ll dp[505][250005];

int main(){
    fastio;
    int n;
    cin>>n;
    if(n %4 == 1 || n%4 == 2) {cout<<0<<endl;return 0;}
    int aux = n*(n+1)/2;
    int x = aux/2-n;
    f(i,0,n+1) dp[i][0] = 1;
    for(int i = 1;i <= n-1;i++){
        for(int j = 1; j <= x;j++){
            if((j <= (i*(i+1)/2)) && j>=i){
                dp[i][j] = dp[i-1][j] + dp[i-1][j-i];
            }
            else dp[i][j] = dp[i-1][j];
            dp[i][j]+=MOD;
            dp[i][j]%=MOD;
        }
    }
    dp[n-1][x] += MOD;
    cout<<dp[n-1][x]%MOD<<endl;
}




