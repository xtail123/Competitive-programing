//nani?
//omo ta tori da
#include<bits/stdc++.h>
#define pi acos(-1);
#define fs first
#define sc second
#define f(i,a,b) for( int i = a; i < b ; i++ )
//#define inf 1LL<<62
typedef long long ll;
using namespace std;
// ac cmtr;
const ll MAX_N = 2e5+5;

//---------------------------

struct node{
    ll val;

    node* left, *right;

    node(){};
    node(node *l,node *r,ll v){
        left = l;
        right = r;
        val = v;
    }
};
ll n;
ll a[MAX_N];
//poller in the segment tree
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
        cur -> val = value;
        //cur->val = value;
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
    //fastio;
    ll tc; tc = 1;// scanf("%d",&tc);//cin >> tc;
    ll j = 0,cont = 1;
    while(tc--){
        ll m;
        scanf("%lld",&n);
        scanf("%lld",&m);
        //prllf("Case %d:\n",cont);
        for(ll i=0;i<n;i++){
            ll num;
            scanf("%lld",&num);
            a[i] = num;
        }
        //f(i,0,n) cout<<a[i]<<" "<<endl;
        node* root = new node(NULL,NULL,0);
        build(root,0,n-1);
        version[0] = root;
        //build();
        while(m--){
            ll id;
            scanf("%lld",&id);
            if(id==2){
                ll p,q;
                scanf("%lld",&p);
                scanf("%lld",&q);
                printf("%lld\n",query(version[j],0,n-1,p-1,q-1));
                //prllf("%lld\n",query(version[j],0,n-1,b,b));
                //update(b);
                /*for(ll i=1;i<=2*n-1;i++){
                    cout<<tree[i]<<" ";
                }*/
            }
            else{
                ll p,q;
                scanf("%lld",&p);
                scanf("%lld",&q);
                //prllf("version : %d\n",j);
                j++;
                version[j] = new node(NULL,NULL,0);
                update(version[j-1],version[j],0,n-1,p-1,q);
                //update1(p,q);
            }
        }
        cont++;

    }


   
}