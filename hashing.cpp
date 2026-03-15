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
typedef long double ld;
using namespace std;
using namespace __gnu_pbds;
const ll inf=1e18+7;
const ll INF = 1e18+7;
const ll MOD=1e9+7;
//const ll mod=1e9+7;
// ac cmtr;
const int MX = 1e6 + 5;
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
 
ll v1_1[MX],v2_1[MX],v1_2[MX],v2_2[MX];
const int p1 = 41;
const int p2 = 31;
const int m = 1e9 +9;
ll p1_pow[MX],p2_pow[MX];
string s,t;
ll pos = -1;

void hashing(){
    //v[0] = (s[0] - 'a' + 1);
    for(int i = 0 ; i< s.size(); i++) {
        v1_1[i+1] = (v1_1[i] + (s[i] - 'A' + 1)*p1_pow[i]) % m;
        v1_2[i+1] = (v1_2[i] + (s[i] - 'A' + 1)*p2_pow[i]) % m;
    }
    for(int i = 0 ; i< t.size(); i++) {
        v2_1[i+1] = (v2_1[i] + (t[i] - 'A' + 1)*p1_pow[i]) % m;
        v2_2[i+1] = (v2_2[i] + (t[i] - 'A' + 1)*p2_pow[i]) % m;
    }
}

bool ok(ll k){
    if(k < 0) return true;
    set <ll> rep1,rep2;
    ll n = s.size();
    for(int i = n; i >= k ; i--){
        ll val1 = (v1_1[i] - v1_1[i-k] + m) % m;
        ll val2 = (v1_2[i] - v1_2[i-k] + m) % m;
        val1 = (val1*p1_pow[n-i]) % m; 
        val2 = (val2*p2_pow[n-i]) % m;       
        rep1.insert(val1),rep2.insert(val2);
    }
    for(int i = n; i >= k ; i--){
        ll val1 = (v2_1[i] - v2_1[i-k] + m) % m;
        ll val2 = (v2_2[i] - v2_2[i-k] + m) % m;
        val1 = (val1*p1_pow[n-i]) % m; 
        val2 = (val2*p2_pow[n-i]) % m;    
        if(rep1.count(val1) && rep2.count(val2) ){
            pos = i-k;return true;
        }    
    }
    return false;
}
int main(){
    fastio;
    p1_pow[0] = 1;
    p2_pow[0] = 1;
    f(i,1,MX){
        p1_pow[i] = (p1_pow[i-1] * p1) % m;
        p2_pow[i] = (p2_pow[i-1] * p2) % m;
    }
    ll n; cin >> n;
    cin >> s >> t;
    hashing();
    ll ini = -2,fin = n + 1;
    while((fin - ini) > 1){
        ll mid = (ini + fin) >> 1;
        if(ok(mid)){
            ini = mid;
        }   
        else{
            fin = mid;
        }
    }
    //trace(pos,ini);
    string ans = t.substr(pos,ini);
    cout << ans << endl;
 
 
} 