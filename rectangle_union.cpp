//nani?
#include<bits/stdc++.h>
 
#define fs first
#define sc second
#define pb push_back
#define f(i,a,b) for( int i = a; i < b ; i++ )
#define sor(a) sort( a.begin(), a.end() )
#define rsor(a) sort( a.rbegin(), a.rend() )
#define fastio ios_base::sync_with_stdio(0);cin.tie(0)
typedef long long ll;
typedef double ld;
using namespace std;
const ll inf=1e18+7;
const ll INF = 1e18+7;
const ll mod=1e9+7;
// ac cmtr;
//const int MX = 1e6 +5;
 
#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
//---------------------------
 
class Rectangle{
    public:
    ll x1 , y1 , x2 , y2;
    static Rectangle empt;
    Rectangle(){
        x1=y1=x2=y2=0;
    }
    Rectangle(ll X1,ll Y1,ll X2,ll Y2){
        x1 = X1; y1=Y1;
        x2 = X2; y2=Y2;
    }
    Rectangle intersect(Rectangle R){
        if(R.x1 >= x2 || R.x2 <= x1) return empt;
        if(R.y1 >= y2 || R.y2 <= y1) return empt;
        return Rectangle(max(x1 , R.x1) , max(y1 , R.y1) , min(x2 , R.x2) , min(y2 , R.y2));
    }
};
struct Event{
    ll x,y1,y2,type;
    Event(){}
    Event(ll x,ll y1,ll y2,ll type):x(x) , y1(y1) , y2(y2) , type(type){}
};
bool operator < (const Event&A , const Event&B){
    return A.x < B.x;
}
const int MX=(1<<17);
struct Node{
    ll prob , sum , ans;
    Node(){}
    Node(ll prob,ll sum,ll ans):prob(prob) , sum(sum) , ans(ans){}
};
Node tree[MX*4];
ll interval[MX];
void build(ll x,ll a,ll b){
    tree[x] = Node(0 , 0 , 0);
    if(a==b){
        tree[x].sum+=interval[a];
        return;
    }
    build(2*x,a,(a+b)/2);
    build(2*x+1,(a+b)/2+1,b);
    tree[x].sum = tree[x*2].sum + tree[x*2+1].sum;
}
ll ask(ll x){
    if(tree[x].prob) return tree[x].sum;
    return tree[x].ans;
}
ll st,en,V;
void update(ll x,ll a,ll b){
    if(st>b || en<a) return;
    if(a>=st && b<=en){
        tree[x].prob+=V;
        return;
    }
    update(2*x,a,(a+b)/2);
    update(2*x+1,(a+b)/2+1,b);
    tree[x].ans = ask(2*x) + ask(2*x+1);
}
Rectangle Rectangle::empt = Rectangle();
vector < Rectangle > Rect;
vector < ll > sorted;
vector < Event > sweep;
void compressncalc(){
    sweep.clear();
    sorted.clear();
    for(auto R : Rect){
        sorted.push_back(R.y1);
        sorted.push_back(R.y2);
    }
    sort(sorted.begin() , sorted.end());
    sorted.erase(unique(sorted.begin() , sorted.end()) , sorted.end());
    ll sz = sorted.size();
    for(int j=0;j<sorted.size() - 1;j++)
        interval[j+1] = sorted[j+1] - sorted[j];
    for(auto R : Rect){
        sweep.push_back(Event(R.x1,R.y1,R.y2,1));
        sweep.push_back(Event(R.x2,R.y1,R.y2,-1));
    }
    sort(sweep.begin() , sweep.end());
    build(1,1,sz-1);
}
ll ans;
void Sweep(ll n){
    ans=0;
    if(sorted.empty() || sweep.empty()) return false;
    ll last = 0 , sz_ = sorted.size();
    for(int j=0;j<sweep.size();j++){
        ans+= 1ll * (sweep[j].x - last) * ask(1);
        last = sweep[j].x;
        V = sweep[j].type;
        st = lower_bound(sorted.begin(),sorted.end(),sweep[j].y1) - sorted.begin() + 1;
        en = lower_bound(sorted.begin(),sorted.end(),sweep[j].y2) - sorted.begin();
        update(1 , 1 , sz_-1);
    }
}

int main(){
    //fastio;
    ll n,m; cin >> n >> m;
    f(i,0,m){
    	ll a,b,x,y; cin >> a >> b >> x >> y;
    	Rect.pb(Rectangle(a,b,x,y));
    }
  	compressncalc();
    sweep();
    cout << ans << endl;
  
}