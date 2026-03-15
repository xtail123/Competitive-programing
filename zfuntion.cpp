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
const ll inf=1e10+6;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MAX_N = 1e5+5;
const int LG = 25;

#define TRACE
#ifdef TRACE
#define trace(...) __f(#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f(const char* name, Arg1&& arg1) {
  cout << name << " : " << arg1 << endl;}
 
template <typename Arg1, typename... Args>
void __f(const char* names, Arg1&& arg1, Args&&... args) {
  const char* comma = strchr(names + 1, ',');
  cout.write(names, comma - names) << " : " << arg1<<" | ";
  __f(comma+1, args...);}
#else
#define trace(...)
#endif
//---------------------------

int z[4*MAX_N];
// maximo substring en comun en la posicion z[i] 

void zfuntion(string s){
    int l=0,r=0;
    f(i,1,s.size()){
        if(i>r){
            l = r = i;
            while(r < s.size() && s[r] == s[r-l]) r++;
            z[i] = r-l;
            r--;
        }
        else{
            int k1= i-l;
            if(z[k1] < r-i+1) z[i] = z[k1];
            else{
                l = i;
                while(r < s.size() && s[r] == s[r-l]) r++;
                z[i] = r-l;
                r--;
            }
        }
    }
}

int main(){
    //fastio;
    int n,m;
    cin>>n;
    f(i,0,n){
        string a;
        cin>>a;
        f(j,0,a.size()+1) z[j] = 0;
        zfuntion(a);
        ll ans = a.size();
        f(j,1,a.size()) ans+=z[j];
        cout<<ans<<endl;
    }

 
}