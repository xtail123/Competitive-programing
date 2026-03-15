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
const ll mod=1e9+7;
// ac cmtr;
const ll MAX_N = 1e5;

ll p[10005];
ll t[10005];
void uni(ll x,ll y){
    if (find(x)== find(y)) return;
    ll a=find(x);
    ll b=find(y);
    p[a]=b;
    //falta esto de tamaños arreglar pero solo si es necesario
    //t[a]+=t[b];

}
int find(ll x){
    if (p[x] == x) return x;
    else return find(p[x]);
}

int main(){
    fastio;
    ll n;
    cin>>n;
    f(i,0,n) p[i]=i;
}   
