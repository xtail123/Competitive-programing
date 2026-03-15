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
const int MAX_N = 5*1e5+505;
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

struct state {int len,link;map<char,int> next;}; //clear next!!
state st[MAX_N];
bool is_clone[MAX_N];
vector <int> k1;
vector <int> adj[MAX_N];
int fp[MAX_N];
ll dp[MAX_N];
/*
unordered_map <int,int> cnt;
set <pair <int,int> > pos;
*/
int sz,last,rep;

void sa_init(){
	last=st[0].len=0;sz=1;
	st[0].link=-1;
}
void sa_extend(char c){
	int k=sz++,p;
	st[k].len=st[last].len+1;
  	fp[k] = st[k].len -1;
	for(p=last;p!=-1&&!st[p].next.count(c);p=st[p].link)st[p].next[c]=k;
  	if(p==-1){
    	st[k].link=0;
    }
	else {
		int q=st[p].next[c];
		if(st[p].len+1==st[q].len){
          st[k].link=q;
        }
		else {
			int w=sz++;
			st[w].len=st[p].len+1;
			st[w].next=st[q].next;st[w].link=st[q].link;
			for(;p!=-1&&st[p].next[c]==q;p=st[p].link)st[p].next[c]=w;
			st[q].link=st[k].link=w;
          	fp[w] = fp[q];
          	is_clone[w] = 1; 
		}
	}
	last=k;
}

//encuentra un patron
bool seguir(string p){
	int j = 0;
  	int k = 0;
  	while(j < p.size() && st[k].next.count(p[j])){
      	k = st[k].next[p[j]];
      	j++; 
    }  
  	rep = k;
    if(j == p.size()) return true;
  	else return false;
}
void build(){
	f(i,1,sz+1){
    	adj[st[i].link].pb(i);
    }
}
void dfs(int v){  	
  	//if(!is_clone[v])k1.pb(fp[v] - p + 1); //nunca dude bc
  	for(auto xd : adj[v]){
    	dfs(xd);
      	dp[v] += dp[xd];
    }
}
        
        
int main(){
    fastio;
  	string s;
  	cin>>s; 
  	sa_init();
  	f(i,0,s.size()) {sa_extend(s[i]);dp[last]++;}
  	build();
  	dfs(0);
  	ll ans = 0;
  	f(i,0,sz){
      	int k = st[i].link;
      	ans +=(st[i].len - st[k].len)*(dp[i]*(dp[i]+1)/2);
    }
	cout<<ans<<endl;
}