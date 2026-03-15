//nani?
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update
#include <ext/pb_ds/detail/standard_policies.hpp>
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
using namespace __gnu_pbds;
const int inf=1e7;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MAX_N = 2e5+5;
//bloque maximo para el n max; 
const int BLOCK = sqrt(30000);
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update>ordered_set;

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
 


bool p[1000005];
ll divi[1000005]; 

void criba(){
    int n=1000005;
    p[0]=false;
    p[1]=false;
    for(int i=2;i<=n;i++){
        p[i]=true;
        divi[i]=2;
    }
    divi[1] = 1;
    for(int i=2;i<=sqrt(n);i++){
        //if (p[i]==true){
            for(int j=i*i;j<n;j=j+i){
                divi[j]++; 
                if(j != i*i ) divi[j]++;
                p[j]=false;
            }
        
    }
}


int main() {
    //ios_base::sync_with_stdio(false);
    fastio;
    criba();
    set <int> s;
    s.insert(6);s.insert(10);s.insert(14);s.insert(22);s.insert(26);
    s.insert(34);s.insert(38);s.insert(15);s.insert(21);s.insert(33);
    s.insert(39);s.insert(51);s.insert(35);s.insert(77);s.insert(91);
    s.insert(55);s.insert(65);
    vector <int> ans;
    vector <int> pru;
    f(i,1,1000001){
        if(s.count(divi[i])) ans.pb(i);
    }
    ll sz=9;
    f(i,0,ans.size()){
        if((i+1)%sz==0) {cout<<ans[i]<<endl;}
    }
}