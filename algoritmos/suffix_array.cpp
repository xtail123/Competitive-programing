//nani?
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
const ll inf=1e10+6;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MAX_N = 4*1e5+5;
const int LG = 25;
 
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
int n;
string s;
//en p esta el suffix array
int p[MAX_N];
int c[MAX_N];
 
void cont_sor(){
    vector <int> cnt(n);
    f(i,0,n){
        cnt[c[i]]++;
    }
    vector <int> p1(n);
    vector <int> pos(n);
    pos[0] = 0 ;
    f(i,1,n) pos[i] = pos[i-1] + cnt[i-1];
    f(i,0,n){
        int cur = c[p[i]];
        p1[pos[cur]] = p[i];
        pos[cur]++;
    }
    f(i,0,n){
        p[i] = p1[i];
    }
}

bool check(int ind,string pa){
    if((p[ind] + pa.size()) > n ){
        string p1 = s.substr(p[ind]);
        if(p1 <= pa ) return true;
        else return false;
    }
    string  k = s.substr(p[ind],pa.size());
    if(k <= pa) return true;
    return false;
}
bool is_string(string pa){
    int ini = 0,fin = n;
    while((fin-ini) > 1){
        int mid = (ini+fin)>>1;
        if(check(mid,pa)) ini = mid;
        else fin = mid;
    }
    string k1 = s.substr(p[ini],pa.size());
    if( k1 == pa) return true;
    return false;

}
 
int main(){
    fastio;
    cin >> s;
    s += '$';
    n = s.size();
    int q;cin>>q;
    vector <string> ans(q);
    f(i,0,q) cin>>ans[i]; 
    //--
    vector <pair <char , int > > a(n);
    f(i,0,n) a[i] = {s[i],i};
    sor(a);
    f(i,0,n) p[i] = a[i].sc;
    c[p[0]] = 0;
    f(i,1,n){
        if( a[i].fs == a[i-1].fs) c[p[i]] = c[p[i-1]];
        else c[p[i]] = c[p[i-1]] + 1;
    }
    //transicion
    int k = 0;
    while( (1<<k) < n){
        f(i,0,n){ 
            p[i] = (p[i] - (1<<k) + n) % n;
        }
        cont_sor();
        vector <int> c1(n);
        c1[p[0]] = 0;
        f(i,1,n){
            pair <ll,ll> now = {c[p[i]],c[(p[i] + (1<<k)) % n]};
            pair <ll,ll> prev = {c[p[i-1]],c[(p[i-1] + (1<<k)) % n]};
            if( now == prev) c1[p[i]] = c1[p[i-1]];
            else c1[p[i]] = c1[p[i-1]] + 1;
        }
        f(i,0,n){
            c[i] = c1[i];
        }
        k++;
    }
    //despues de esto modificar
  	//f(i,0,n) trace(c[i]);
  	//f(i,0,n) trace(p[i]);
    f(i,0,ans.size()){
        if(is_string(ans[i])) cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
    } 
 
 
}