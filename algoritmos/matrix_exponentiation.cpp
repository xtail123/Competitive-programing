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
//#define MOD 1000000007
typedef long long ll;
//typedef double ld;
using namespace std;
//const ll inf=1e10+6;
const ll MOD=1e9+7;
//const ll mod=998244353;
// ac cmtr;
//const int MAX_N = 1e6+5;
//const int LG = 25;

#define trace(...) fff(#__VA_ARGS__, __VA_ARGS__)
template<typename t> void fff(const char* x, t&& val1) { cout<<x<< " : "<<val1<<"\n";}
template<typename t1, typename... t2> void fff(const char* x, t1&& val1, t2&&... val2){
    const char* xd=strchr(x+1, ',');
    cout.write(x, xd-x)<<" : "<<val1<<" | ";
    fff(xd+1, val2...);
}
 
//---------------------------

struct matrix{
    ll arr[2][2];
    void clear(){
        memset(arr,0,sizeof(arr));
    }
};
matrix ones;

matrix mul(matrix a,matrix b){
    matrix ans;
    ans.clear();
    //int m = 2;
    f(i,0,2){
        f(j,0,2){
            //ans.arr[i][j] = 0;
            f(k,0,2){
                ans.arr[i][j] += (a.arr[i][k]*b.arr[k][j])%MOD;
                ans.arr[i][j]%=MOD;
            }
        }
    }
    return ans;
}

matrix bp(matrix a,ll ex){
    if(ex == 0) return ones;
    if(ex&1){
        return mul(a,bp(a,ex-1));
    }
    matrix aux = bp(a,ex/2);
    return mul(aux,aux);
}



int main(){
    fastio;
    int tc;
    //scanf("%d",&tc);
    cin>>tc;    
    ones.clear();
    f(i,0,2) ones.arr[i][i] = 1;
    while(tc--){
        ll a,n;
        //scanf("%lld%lld",&a,&n);
        cin>>a>>n;
        n = abs(n);
        if(n==0){cout<<"2"<<endl;continue;}
        if(n==1){cout<<a%MOD<<endl;continue;}
        //trace(a,n);
        matrix p;
        p.arr[0][0] = a%MOD;
        p.arr[0][1] = MOD-1;
        p.arr[1][0] = 1;
        p.arr[1][1] = 0;
        matrix res = bp(p,n-1);
        //trace(res.arr[0][0],res.arr[0][1]);
        ll ans = (((a%MOD) * res.arr[0][0])%MOD + (2*res.arr[0][1])%MOD)%MOD;  
        ans = (ans+MOD)%MOD;
        //printf("%lld\n",ans);  
        cout<<ans<<endl;
        //cout<<"ga"<<endl;
    }

}




