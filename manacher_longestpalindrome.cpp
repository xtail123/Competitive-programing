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

int ma[4*MAX_N];
// substring palindrome mas largo dentro de un string 

pair <int,int> manacher(string s){
    int l=0,r=0;
    for(int i = 0;i<s.size();){
        while( l > 0 && r < s.size()-1 && s[l-1] == s[r+1]) l--,r++;
        ma[i] = r-l+1;
        if(r == s.size()-1) break;
        //new center
        int nc= r+ (i%2==0 ? 1 : 0);
        for(int j = i+1;j <= r;j++){
            ma[j] = min(ma[i-(j-i)], 2*(r-j)+1);
            if(j+ma[i-(j-i)]/2 == r){
                nc = j;
                break;
            }
        }
        i = nc;
        r = i + ma[i]/2;
        l = i - ma[i]/2;
    }
  	//f(i,0,s.size()) trace(ma[i]);
    int maximo = -1;
    f(i,0,s.size()){
        //int v = ma[i]/2;
        if(ma[i] > maximo) maximo = ma[i];
    }
    int ans = 0;
    f(i,0,s.size()){
        if(ma[i] == maximo) ans++;
    }
    return {maximo/2,ans};

}

int main(){
    //fastio;
    int n;cin>>n;
  	f(i,0,n){
    	string a;
      	cin>>a;
      	string aux = "$";
        f(i,0,a.size()){
            aux += a[i];
            aux += '$';
        }
      	f(j,0,2*a.size()+1) ma[j] = 0;
      	pair <int,int> ans = manacher(aux);
      	cout<<ans.fs<<" "<<ans.sc<<endl;
    }
 
}