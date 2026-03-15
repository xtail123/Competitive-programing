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
const int MX = 1e6 +5;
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
//const int MOD=998244353;
const int RT=3,MAXN=1<<20;
typedef vector<ll> poly;
// FFT
struct CD {
    double r,i;
    CD(double r=0, double i=0):r(r),i(i){}
    double real()const{return r;}
    void operator/=(const int c){r/=c, i/=c;}
};
CD operator*(const CD& a, const CD& b){
    return CD(a.r*b.r-a.i*b.i,a.r*b.i+a.i*b.r);}
CD operator+(const CD& a, const CD& b){return CD(a.r+b.r,a.i+b.i);}
CD operator-(const CD& a, const CD& b){return CD(a.r-b.r,a.i-b.i);}
const double pi=acos(-1.0);
// NTT
/*
struct CD {
    int x;
    CD(int x):x(x){}
    CD(){}
    int get()const{return x;}
};
CD operator*(const CD& a, const CD& b){return CD(mulmod(a.x,b.x));}
CD operator+(const CD& a, const CD& b){return CD(addmod(a.x,b.x));}
CD operator-(const CD& a, const CD& b){return CD(submod(a.x,b.x));}
vector<int> rts(MAXN+9,-1);
CD root(int n, bool inv){
    int r=rts[n]<0?rts[n]=pm(RT,(MOD-1)/n):rts[n];
    return CD(inv?pm(r,MOD-2):r);
}
*/
CD cp1[MAXN+9],cp2[MAXN+9];
int R[MAXN+9];
void dft(CD* a, int n, bool inv){
    f(i,0,n)if(R[i]<i)swap(a[R[i]],a[i]);
    for(int m=2;m<=n;m*=2){
        double z=2*pi/m*(inv?-1:1); // FFT
        CD wi=CD(cos(z),sin(z)); // FFT
        // CD wi=root(m,inv); // NTT
        for(int j=0;j<n;j+=m){
            CD w(1);
            for(int k=j,k2=j+m/2;k2<j+m;k++,k2++){
                CD u=a[k];CD v=a[k2]*w;a[k]=u+v;a[k2]=u-v;w=w*wi;
            }
        }
    }
    if(inv) f(i,0,n)a[i]/=n; // FFT
    //if(inv){ // NTT
    //  CD z(pm(n,MOD-2)); // pm: modular exponentiation
    //  fore(i,0,n)a[i]=a[i]*z;
    //}
}
poly multiply(poly& p1, poly& p2){
    ll n=p1.size()+p2.size()+1;
    ll m=1,cnt=0;
    while(m<=n)m+=m,cnt++;
    f(i,0,m){R[i]=0;f(j,0,cnt)R[i]=(R[i]<<1)|((i>>j)&1);}
    f(i,0,m)cp1[i]=0,cp2[i]=0;
    f(i,0,p1.size())cp1[i]=p1[i];
    f(i,0,p2.size())cp2[i]=p2[i];
    dft(cp1,m,false);dft(cp2,m,false);
    f(i,0,m)cp1[i]=cp1[i]*cp2[i];
    dft(cp1,m,true);
    poly res;
    n-=2;
    f(i,0,n)res.pb((ll)floor(cp1[i].real()+0.5)); // FFT
    //fore(i,0,n)res.pb(cp1[i].x); // NTT
    return res;
}
const int N = 120005;

int main() {
    fastio;
    ll n; cin >> n;
    vector <ll> v(N),g(N),p(N);
    f(i,0,N) v[i] = g[i] = p[i] = 0;
    f(i,0,n) cin >> a[i];
    f(i,0,n) a[i]+=20000; 
    sort(a,a+n);
    f(i,0,n){
        v[a[i]] = 1;
        g[2*a[i]] = 1;
        p[3*a[i]] = 1;
    }
    vector <ll> rep = multiply(v,v);
    rep = multiply(rep,v);
    vector <ll> cur = multiply(v,g);
    f(i,0,cur.size()) cur[i]*=3;
    f(i,0,min(rep.size(),cur.size())){
        rep[i] -= cur[i];
    }
    f(i,0,min(rep.size(),p.size())){
        rep[i] += 2*p[i];
    }
    f(i,0,rep.size()){
        if(rep[i] != 0){
            cout << i-60000 << " : "<< rep[i]/6 << endl;
        }

    }

 
} 