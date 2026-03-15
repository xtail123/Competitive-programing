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
const int MAX_N = 2*1e6+5;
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

vector <int > adj[MAX_N];
int dp[MAX_N];
//para buscar patrones creo el trie de patrones a buscar y busco sobre el texto
struct AC{
    static const int K = 1 << 8;//numero caracteres
    struct node {
        int nxt[K], go[K], link, leaf, par, len; 
        char pch;
        node(int par = -1, char pch = '$') : par(par), pch(pch) {
            fill(begin(nxt), end(nxt), -1);
            fill(begin(go), end(go), -1);
            leaf = false;
            link = -1;
        }
    };
    vector <node> tree;
  	//necesario para inicializar;
    AC(){
    	tree.resize(1);
    }
    int add(string str) {
        int ptr = 0, l = 0;
        for(auto ch: str) {
            if(tree[ptr].nxt[ch] == -1) {
                tree[ptr].nxt[ch] = tree.size();
                tree.push_back(node(ptr, ch));
            }
            ptr = tree[ptr].nxt[ch];
            tree[ptr].len = ++l;
        }
        tree[ptr].leaf = true;
      	//puede ser void solo retorna el ultimo estado aqui
        return ptr;
    }

    int get_link(int v) {
        if(tree[v].link == -1) {
            if(v == 0 || tree[v].par == 0) {
                tree[v].link = 0;
            } else {
                tree[v].link = go(get_link(tree[v].par), tree[v].pch);
            }
        }
        return tree[v].link;
    }
    int go(int v, char ch) {
        if(tree[v].go[ch] == -1) {
            if(tree[v].nxt[ch] != -1) {
                tree[v].go[ch] = tree[v].nxt[ch];
            } else {
                tree[v].go[ch] = (v == 0) ? 0 : go(get_link(v), ch);
            }
        }
        return tree[v].go[ch];
    }

}ac;
void build(){
  	// todos los estados del trie para crear el arbol
  	//desde el 1 ya que el 0 se apunta a si mismo y es el null
	f(i,1,ac.tree.size()){
    	adj[ac.get_link(i)].pb(i);//coneccion del arbol
    }
  
}
void dfs(int ini){
  	//dp[x] indica la candidad de veces que aparece 
  	//el substring que se forma hasta el estado x (en el trie) 
	for(auto xd : adj[ini]){
    	dfs(xd);
      	dp[ini] += dp[xd];
    }
}
int main(){
    int n,m;
    cin>>n;
    vector <int> rep;
    f(i,0,n){
        string a2;cin>>a2;
      	//añado los ultimos estados que es donde veo sus repeticiones
        rep.pb(ac.add(a2));
    }
  	//f(i,0,rep.size()) trace(rep[i]);
  	build();
    cin>>m;
    f(i,0,m){
        string s2;cin>>s2;
      	int state = 0;
      	for(auto xd : s2){
        	//buscamos sobre todo el string si cae en los patrones que queremos
          	state = ac.go(state,xd);
          	dp[state]++;
          	//trace(state,xd);
        }
    }
  	dfs(0);
  	f(i,0,rep.size()){
      	cout<<dp[rep[i]]<<endl;
      	//trace(rep[i]);
        //cout << search(rep[i])<<endl;
    }
  	
	//f(i,0,ac.tree.size()) trace(dp[i]);
    return 0;
}