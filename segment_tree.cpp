#include<bits/stdc++.h>
#define pi acos(-1);
#define fs first
#define sc second
#define pb push_back
#define mp make_pair
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
//#define inf 1LL<<62
typedef long long ll;
using namespace std;
const ll inf=1e9;
// ac cmtr;
const ll MAX_N = 1e5;

struct aea {ll sum_max,sum,prefijo,sufijo;};

aea tree[2 * MAX_N];
ll a[2*MAX_N];

aea solve(aea a,aea b){
    aea ans;
    ans.sum=a.sum+b.sum;
    ans.prefijo=max(a.prefijo,a.sum+b.prefijo);
    ans.sufijo=max(b.sufijo,a.sufijo+b.sum);
    return ans;
    //ans.sum_max=max(max(a.sum_max,b.sum_max),)
}

void build(ll v,ll tl,ll tr,ll a[]){
    if(tl==tr){
        tree[v].sum=tree[v].sum_max=tree[v].prefijo=tree[v].sufijo=a[tl];
    }
    else{
        ll tm=(tl+tr)/2;
        build(2*v,tl,tm,a);
        build(2*v+1,tm+1,tr,a);
        tree[v]=solve(tree[2*v],tree[2*v+1]);
    }
    //listo 
}

aea query(ll v, ll tl, ll tr, ll l, ll r) {
    //cout<<"hola";
    if (l > r) return {0,0,0,0};
    if (tl == l && tr == r){
      return tree[v];
    } 
    //push(v);
    ll tm=(tl+tr)/2;
    return solve(query(2*v, tl, tm, l, min(r, tm)),query(2*v+1, tm + 1, tr, max(l, tm+ 1), r));
}





int main(){
    //fastio;
    ll casos;
    cin>>casos;
    while(casos--){
        ll n;
        cin>>n;
        for(int i=0;i<n;i++){
            cin>>a[i];
        }
        build(1,0,n-1,a);
        ll m;
        cin>>m;
        while(m--){
            ll x1,y1,x2,y2;
            cin>>x1>>y1>>x2>>y2;
            if(x2>y1){
                ll ans1=query(1,0,n-1,y1-1,x2-1).sum;
                ll ans2=0;
                if(y1>1) {ans2=query(1,0,n-1,x1-1,y1-2).sufijo;}
                ll ans3=query(1,0,n-1,x2,y2-1).prefijo;
                cout<<ans1+ans2+ans3<<endl;
            }
            else{
                ll ans1=query(1,0,n-1,x2-1,x2-1).sum;
                ll ans2=0;
                if(x2>1){ ans2=query(1,0,n-1,x1-1,x2-2).sufijo;}
                ll ans3=query(1,0,n-1,x2,y2-1).prefijo;
                //cout<<ans1<<" "<<ans2<<" "<<ans3<<endl;
                cout<<ans1+ans2+ans3<<endl;   
            }
        }
        memset(a,0LL,sizeof(a));
        //memset(tree,0LL,sizeof(tree));

    }

}