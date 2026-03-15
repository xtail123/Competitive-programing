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
//#define inf 1LL<<62
typedef long long ll;
typedef double ld;
using namespace std;
const ll inf=1e9;
const ll MOD=1e9+7;
// ac cmtr;
const ll MAX_N = 1e5;
#define TRACE
#ifdef TRACE
#define trace(...) __f(#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f(const char* name, Arg1&& arg1) {
  cerr << name << " : " << arg1 << endl;}
 
template <typename Arg1, typename... Args>
void __f(const char* names, Arg1&& arg1, Args&&... args) {
  const char* comma = strchr(names + 1, ',');
  cerr.write(names, comma - names) << " : " << arg1<<" | ";
  __f(comma+1, args...);}
#else
#define trace(...)
#endif
//---------------------------

ll arr[3005][3005];
deque <char> ans;

void lcs(string a,string b,ll n,ll m){
    f(i,1,n+1){
        f(j,1,m+1){
            //if(i==0 && j==0) arr[]
            if(a[i-1]==b[j-1]) arr[i][j]=arr[i-1][j-1]+1;
            else arr[i][j]=max(arr[i-1][j],arr[i][j-1]);
        }
    }
    a='0'+a;
    b='0'+b;
    ll p=n,q=m;
    while(p>0 && q>0){
        if(a[p]==b[q]) {ans.push_front(a[p]);p--;q--;}
        else if(arr[p-1][q]>arr[p][q-1]){
            p--;
        }
        else {
            q--;
        }
        
    }

    
    
    
    //return arr[n][m];
}



int main(){
    fastio;
    string a,b;
    cin>>a>>b;
    lcs(a,b,a.size(),b.size());
    //ll ans1=lcs(a,b,a.size(),b.size());
    //cout<<ans1<<endl;
    f(i,0,ans.size()){
        cout<<ans[i];
    }
    return 0;
}   

