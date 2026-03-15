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

ll a[MX];
struct node {
  bool endmark;
  node* next[27];
  //ll cnt;
  node(){
    //cnt = 0;
    endmark = false;
    for(int i = 0; i < 26; i++)
      next[i] = NULL;
  }
} *root;

void insert(string s){
  node* curr = root;
  for(int i = 0; i < s.size(); i++){
    int id = s[i] - 'a';
    if(curr->next[id] == NULL)
      curr->next[id] = new node();
    curr = curr->next[id];
    //curr -> cnt = curr -> cnt + 1;
  }
  curr->endmark = true;
}

bool search(string s){
  node* curr = root;
  for(int i = 0; i < s.size(); i++){
    int id = s[i] - 'a';
    if(curr->next[id] == NULL){
        return false;
        //return 0
    }
    curr = curr->next[id];
  }
  //return curr-> cnt;
  return (curr ->endmark);
}
//para borrar
bool isEmpty(node* root){
    for (int i = 0; i < 26; i++)
        if(root->next[i]) return false;
    return true;
}
node* remove(node* root, string s, int d = 0){
    if (root == NULL) return NULL;
    if (d == s.size()) {
        if (root->endmark) root->endmark = false; 
        if (isEmpty(root)) {
            delete (root);
            root = NULL;
        }
        return root;
    }    
    int id = s[d] - 'a';
    root->next[id] = remove(root->next[id], s, d + 1);
    if (isEmpty(root) && root->endmark == false) {
        delete (root);
        root = NULL;
    } 
    return root;
}

int main() {
    fastio;
    ll tc; cin >> tc;
    //para borrar -> remove(root,s);
    while(tc--){
        ll n; cin >> n;
        root = new node();
        ll k = 0;
        vector <ll> v;
        v.pb(0);
        f(i,0,n){
            cin >> a[i]; 
            k^= a[i];
            v.pb(k);
            string aux = ga(k);
            insert(aux);
        }
        ll aux2 =-1;
        f(i,0,v.size()){
            string aux = ga(v[i]);
            string rep = search(aux);
            ll p = conv(rep);
            if(p > aux2) aux2 = p;
        }
        cout << aux2<< endl;
    }


} 