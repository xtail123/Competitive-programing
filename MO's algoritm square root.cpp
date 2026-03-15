//nani?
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
const int inf=1e7;
const ll MOD=1e9+7;
const ll mod=998244353;
// ac cmtr;
const int MAX_N = 2e5+5;
//bloque maximo para el n max; 
const int BLOCK = sqrt(30000);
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
 


int answer;
struct query
{
    int l,r,ind;
}Q[MAX_N];
int ans[MAX_N];
int a[MAX_N];
int cnt[10*MAX_N];
//unorder_map

//o(1)
void add(int index)
{
    //forzar los arreglos
    cnt[a[index]]++;
    if(cnt[a[index]]==a[index]) answer++;
}

void remove(int index)
{
    cnt[a[index]]--;
    if(cnt[a[index]]==0) answer--;
}

bool cmp(query f,query s)
{
    if((f.l/BLOCK)!=(s.l/BLOCK))
        return (f.l/BLOCK)<(s.l/BLOCK);
    else
        return f.r<s.r;
}
    
int main() {
    //ios_base::sync_with_stdio(false);
    fastio;
    int n,q;
    scanf("%d",&n);
    f(i,0,n) scanf("%d",&a[i]);
    scanf("%d",&q);
    f(i,0,q)
    {
        scanf("%d%d",&Q[i].l,&Q[i].r);
        Q[i].ind=i;
        Q[i].l--;
        Q[i].r--;
    }
    sort(Q,Q+q,cmp);
    int cl=0,cr=0;
    for( int i = Q[0].l; i <= Q[0].r ; i++){
        add(i);
    }
    ans[Q[0].ind] = answer;
    cl= Q[0].l ; cr = Q[0].r ;
    f(i,1,q)
    {
        int left=Q[i].l,right=Q[i].r;
        while(cl<left)
            remove(cl),cl++;
        while(cl>left)
            add(cl-1),cl--;
        while(cr<right)
            add(cr+1),cr++;
        while(cr>right)
            remove(cr),cr--;
        ans[Q[i].ind]=answer;
    }
    f(i,0,q)
        printf("%d\n",ans[i]);
    return 0;
}