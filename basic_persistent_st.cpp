//nani?
//omo ta tori da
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
const ll inf=1e10;
const ll MOD=1e9+7;
const ll mod=998244353;
const ll N = 1e7 + 5;
// ac cmtr;
const int MAX_N = 2e5+5;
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

struct node{
    int val;

    node* left, *right;

    node(){};
    node(node *l,node *r,int v){
        left = l;
        right = r;
        val = v;
    }
};

int a[MAX_N];
//pointer in the segment tree
node* version[MAX_N];

void build(node *n,ll tl,ll tr){
    if(tl == tr){
        n->val = a[tl];
        return;
    }
    ll tm = (tl + tr) >> 1;
    n->left = new node(NULL,NULL,0);
    n->right = new node(NULL,NULL,0);
    build(n->left,tl,tm);
    build(n->right,tm+1,tr);
    //Op st
    n->val = n->left->val + n->right->val;
}
//prev and cur for versions
void update(node* prev,node* cur,ll tl,ll tr,ll index,ll value){
    if(index > tr || index <tl || tl > tr) return;
    if(tl == tr){
        //new version
        cur->val = value;
        return;
    }
    ll tm = (tl + tr) >>1; 
    if(index <= tm){
        cur->right = prev->right;

        cur->left = new node(NULL,NULL,0);
        update(prev->left,cur->left,tl,tm,index,value);
    }
    else{
        cur->left = prev->left;

        cur->right = new node(NULL,NULL,0);
        update(prev->right,cur->right,tm+1,tr,index,value);
    }
    //Op st
    cur->val = cur->left->val + cur->right->val;
}
ll query(node* n,ll tl,ll tr,ll l, ll r){
    if(tr < l || tl >r) return 0;
    if(l <= tl && tr <= r){
        return n->val;
    }
    ll tm =(tl + tr) >> 1;
    //Op st
    return query(n->left,tl,tm,l,r) + query(n->right,tm+1,tr,l,r);
}



int main(){
    fastio;
    ll n,q;
    cin>>n>>q;
    f(i,0,n) cin>>a[i];
    node* root = new node(NULL,NULL,0);
    build(root,0,n-1);
  	//cout<<"ga"<<endl;
    version[0] = root;
    ll j = 0;
    f(i,0,q){
        ll ty,a1,b1,k;
        cin>>ty;
        if(ty == 1){
            cin>>a1>>b1;
            a1--;
            j++;
            version[j] = new node(NULL,NULL,0);
          	//cout<<j<<endl;
            update(version[j-1],version[j],0,n-1,a1,b1);
        }
        else{
            cin>>a1>>b1>>k;
            a1--;b1--;
            cout<<query(version[k],0,n-1,a1,b1)<<endl;
        }
      	//cout<<"hola"<<endl;
    }
    //updates
    /*version[i] = new node(NULL,NULL,0);
    update(version[i-1],version[i],0,n-1,inx,val); */


   
}