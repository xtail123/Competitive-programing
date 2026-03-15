// #pragma GCC optimize ("Ofast,unroll-loops")
// #pragma GCC target ("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
 
#include <bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
 
#define pb push_back
#define ff  first
#define ss second
#define tm1 first
#define tm2 second.first
#define tm3 second.second
#define sz(x) ll(x.size())
#define fill(x, v) memset(x, v, sizeof(x))
#define all(v) (v).begin(), (v).end()
#define FER(i,a,b) for(ll i=ll(a); i< ll(b); ++i)
#define IFR(i,a,b) for(ll i=ll(a); i>=ll(b); --i )
#define fastio ios_base::sync_with_stdio(0); cin.tie(0)
 
#define N 1000002
// #define M 19
 
// #define mod 10000
#define mod1 1000000007
#define mod2 1000000009
#define bas 987625403
#define sqr(x) (x)*(x)  
#define INF 1000000000
 
using namespace std;
using namespace __gnu_pbds;
 
 
typedef long long ll;
typedef pair<ll, ll> ii;
typedef pair<ll, ii > tri;
typedef vector<ll> vi;
typedef vector<ii> vii;
typedef tree<pair<ll, ll>, null_type, less<pair<ll, ll>>, rb_tree_tag, tree_order_statistics_node_update> set_t;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
 
#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
 
template<typename t> void fff(const char* x, t&& val1){
    cout<<x<< " : "<<val1<<endl;
}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}

ll n, gid;
ll rt[1<<17], p[1<<17], id[1<<17], d[1<<17], tsz[1<<17], t[1<<18];
vi adj[1<<17];

inline ll Op(ll a, ll b) { 
    if(a==INF) return b;
    if(b==INF) return a;
    return d[a] > d[b]? b:a;
}
inline void modify(ll p, ll val) { for(p+=n, t[p]=(t[p]==INF? val: INF); p>>=1;) t[p]=Op(t[p<<1], t[p<<1|1]);}
inline ll que(ll l, ll r){
    ll ansl=INF, ansr=INF;
    for(l+=n, r+=n; l<r; l>>=1, r>>=1){
        if(l&1) ansl=Op(ansl, t[l++]);
        if(r&1) ansr=Op(t[--r], ansr);
    }
    return Op(ansl, ansr);
}
inline void dfs(ll u, ll pp, ll depth){
    d[u]=depth, p[u]=pp, tsz[u]=1;
    for(auto xd: adj[u]) if(xd!=pp)
        dfs(xd, u, depth+1), tsz[u]+=tsz[xd];
}

inline void go(ll u, ll root){
    rt[u]=root, id[u]=gid++;
    ll w=-1, bc=0;
    for(auto xd: adj[u]) if(xd!=p[u] and tsz[xd] > w) w=tsz[xd], bc=xd;
    if(bc) go(bc, root);
    for(auto xd: adj[u]) if(xd!=p[u] and xd!=bc) go(xd, xd); 
}

inline void Que(ll a, ll b){
    ll ans=INF;
    while(rt[a] != rt[b]){
        if(d[rt[a]] > d[rt[b]]) swap(a, b);
        ans=Op(ans, que(id[rt[b]], id[b]+1));
        b=p[rt[b]];
    }
    if(d[a] > d[b]) swap(a, b);
    ans=Op(ans, que(id[a], id[b]+1));
    ans==INF? cout<<"-1\n": cout<<ans+1<<"\n";
}
int main(){
    fastio;
    ll a, b, q; cin>>n>>q;
    FER(i, 0, n<<1) t[i]=INF;
    FER(i, 0, n-1){
        cin>>a>>b; a--, b--;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    dfs(0, -1, 0);
    go(0, 0);
    ll t, x;
    FER(i, 0, q){
        cin>>t>>x; x--;
        if(!t){
            modify(id[x], x);
        }
        else{
            Que(0, x);
        }
    }
    return 0;
}