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
const int MAX_N = 1e5+5;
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

// O(nlog^2n) fast suffix array, 0.6s for N = 10^6
const int MAXN = 1000010;
const int MAXLG = 25;
// r is the list of sorted suffixes.
// p is the position of i in the sorted list
int n,t;
int p[MAX_N],r[MAX_N],h[MAX_N];
char s[MAX_N];
int rmq[MAXLG][MAX_N];
int flog2[MAX_N];

void fix_index(int b, int e){
    int lastpk, pk, d;
    lastpk = p[r[b]+t];
    d = b;
    f(i,b,e){
        if (((pk = p[r[i]+t]) != lastpk) && (b > lastpk || pk >= e)){
            lastpk = pk;
            d = i;
        }
        p[r[i]]= d;
    }
}
// Computes the r and p in O(n*log^2(n))
void suff_arr(){
    int bc[256];
    f(i,0,256) bc[i]=0;
    f(i,0,n) bc[(int)s[i]]++;
    f(i,1,256) bc[i] += bc[i-1];
    for (int i = n-1; i >= 0; i--) r[--bc[(int)s[i]]] = i;
    for (int i = n-1; i >= 0; i--) p[i] = bc[(int)s[i]];
    for (t = 1; t < n; t<<=1){
        for (int i = 0, j = 1; i < n; i = j++){
            while (j < n && p[r[j]] == p[r[i]]) ++j;
            if (j-i > 1){
                sort(r+i, r+j, [&](const int& i, const int& j){
                return p[i+t] < p[j+t];
                });
                fix_index(i, j);
            }
        }
    }
}
// Computes the LCP array in O(n) by Kasai-LCP
void initlcp(){
    int tam = 0, j;
    f(i,0,n-1){
        j = r[p[i]-1];
        while(s[i+tam] == s[j+tam]) ++tam;
        h[p[i]-1] = tam;
        if (tam > 0) --tam;
    }
}
// Creates the full LCP by RMQ in O(n*log(n))
void makelcp(){
    initlcp();
    f(i,0,n-1) rmq[0][i] = h[i];
    int lg = 0, pw = 1;
    do{
        f(i,pw,pw*2) flog2[i] = lg;
        lg++; pw*=2;
        f(i,0,n-1){
            if (i+pw/2 < n-1)
            rmq[lg][i] = min(rmq[lg-1][i], rmq[lg-1][i+pw/2]);
            else
            rmq[lg][i] = rmq[lg-1][i];
        }
    }while(pw < n);
}
// LCP in interval [i,j] of the suffix array
int lcp(int i, int j){
    if (i == j) return n - r[i] - 1;
    int lg = flog2[j-i], pw = (1<<lg);
    return min(rmq[lg][i], rmq[lg][j-pw]);
}
void clear1(int n ){
	f(i,0,n+5){
    	p[i] = 0;r[i] = 0;h[i] = 0;flog2[i] = 0;
    }
  	f(i,0,25){
    	f(j,0,n+5){
        	rmq[i][j] = 0;
        }
    }
  t = 0;
}	

int main(){
  	int tc;
  	scanf("%d",&tc);
  	while(tc--){
    	ll aux, suma = 0;
        scanf(" %s", s);
        n = strlen(s);
        aux = n;
        s[n++] = '$';
        suff_arr();
        makelcp();
        ll rep = aux*(aux+1)/2;
        f(i,0,n) suma+=h[i];
      	printf("%lld\n",rep-suma);
        //cout<<rep - suma<<endl;
      	clear1(n);
    }
    
    return 0;


}



