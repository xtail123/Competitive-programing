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

struct node {
  bool endmark;
  node* next[3];
  ll cnt;
  node(){
    cnt = 0;
    endmark = false;
    for(int i = 0; i < 2; i++)
      next[i] = NULL;
  }
} *root;
//agrega y borra pero no pone bool -> endmark
void insert(string s,ll add){
  node* curr = root;
  for(int i = 0; i < s.size(); i++){
    int id = s[i] - '0';
    if(curr->next[id] == NULL)
      curr->next[id] = new node(); 
    curr = curr->next[id];
    curr-> cnt = curr->cnt+ add;
  }
  //curr->endmark = true;
}
string conv(ll n){
    string ans = "";
    vector <char> v;
    for(int i = 0 ; i< 32; i++){
        ll p = n%2; v.pb(p+'0');n/=2;
    }
    for(int i = v.size()-1 ; i >= 0 ; i--) ans += v[i];
    return ans;
}
ll inv(string a){
    ll ans = 0,k = 1;
    for(int i = a.size()-1 ; i>= 0;i--){
        ans += (a[i]-'0')*k;
        k*=2;
    }   
    return ans;
}
string k1,k2;
ll query(node* curr,ll n){
    ll res = 0;
    if(n >= k1.size()) return 0;
    if(k1[n] == '1'  && k2[n] == '1'){
        if(curr->next[1] != NULL) res += curr->next[1]->cnt;
        if(curr->next[0] != NULL) res += query(curr->next[0],n+1);
    }
    else if(k1[n] == '1'  && k2[n] == '0'){
        if(curr->next[1] != NULL) res += query(curr->next[1],n+1);
    }
    else if(k1[n] == '0'  && k2[n] == '1'){
        if(curr->next[1] != NULL) res += query(curr->next[1],n+1);
        if(curr->next[0] != NULL) res += curr->next[0]->cnt;   
    }
    else{
        if(curr->next[0] != NULL) res += query(curr->next[0],n+1);   
    }
    return res;
}
//ll a[MX];

int main() {
    fastio;
    ll q; cin >> q;
    root = new node();
    while(q--){
        ll ty; cin >> ty;
        if(ty == 1){
            ll a; cin >> a;
            string aux = conv(a);
            insert(aux,1);
        }
        else if(ty == 2){
            ll a; cin >> a;
            string aux = conv(a);
            insert(aux,-1);
        }
        else{
            ll a,b; cin >> a >> b;
            k1 = conv(a);k2 = conv(b);
            cout << query(root,0) << endl;
        }

    }


} 