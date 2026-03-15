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
const int MX = 1e5 +5;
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
static const ld EPS = 1e-9;
bool eq(ld a,ld b){
    return fabs(a-b) < EPS;
}
struct pt { 
    ld x, y; 
    pt() : x(0.0), y(0.0){}
    pt(ld _x,ld _y) : x(_x),y(_y) {}
    pt operator + (const pt &b) const {return pt(x+b.x,y+b.y);}
    pt operator - (const pt &b) const {return pt(x-b.x,y-b.y);}
    pt operator * (const pt &b) const {return pt(x*b.x,y*b.y);}
    pt operator * (const ld v) const {return pt(x*v,y*v);}
    pt operator / (const pt &b) const {return pt(x* 1.0/b.x,y* 1.0/b.y);}
    pt operator / (const ld v) const {return pt(x*1.0/v,y*1.0/v);}
    bool operator == (const pt &b) const {return (eq(x,b.x) && eq(y,b.y));}
    bool operator < (const pt &b) const {
        if(eq(x,b.x)){
            if(eq(y,b.y)) return 0;
            return y < b.y;
        }
        return x < b.x;
    }
};

inline ld dot(pt a,pt b) {return (a.x*b.x + a.y*b.y);}
inline ld norm(pt a){ return sqrt(a.x*a.x + a.y*a.y);}
inline ld dotPro(pt a,pt b,pt p){ pt ab = b-a,ap = p-a;return (ab.x*ap.x)  + (ab.y*ap.y);}
inline ld crossPro(pt a,pt b,pt p){ pt ab = b-a,ap = p-a;return (ab.x*ap.y) - (ab.y*ap.x);}
inline ld getAreaTriangulo(pt a,pt b,pt c){return fabs(0.5*crossPro(a,b,c));}

// for convex _hull
bool cmp(pt a, pt b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}
bool cw(pt a, pt b, pt c) {
    return a.x*(b.y-c.y)+b.x*(c.y-a.y)+c.x*(a.y-b.y) < 0;
}
bool ccw(pt a, pt b, pt c) {
    return a.x*(b.y-c.y)+b.x*(c.y-a.y)+c.x*(a.y-b.y) > 0;
}
void convex_hull(vector<pt>& a) {
    if (a.size() == 1)
        return;
    sort(a.begin(), a.end(), &cmp);
    pt p1 = a[0], p2 = a.back();
    vector<pt> up, down;
    up.push_back(p1);
    down.push_back(p1);
    for (int i = 1; i < (int)a.size(); i++) {
        if (i == a.size() - 1 || cw(p1, a[i], p2)) {
            while (up.size() >= 2 && !cw(up[up.size()-2], up[up.size()-1], a[i]))
                up.pop_back();
            up.push_back(a[i]);
        }
        if (i == a.size() - 1 || ccw(p1, a[i], p2)) {
            while(down.size() >= 2 && !ccw(down[down.size()-2], down[down.size()-1], a[i]))
                down.pop_back();
            down.push_back(a[i]);
        }
    }
    a.clear();
    for (int i = 0; i < (int)up.size(); i++)
        a.push_back(up[i]);
    for (int i = down.size() - 2; i > 0; i--)
        a.push_back(down[i]);
}   

struct Circle {
    pt c;
    ld r;
};
  
ld dist(pt a,pt b){
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}
  
bool is_inside(Circle c,pt p){
    return dist(c.c, p) <= c.r;
}
  
pt get_circle_center(ld bx,ld by,ld cx,ld cy){
    ld B = bx * bx + by * by;
    ld C = cx * cx + cy * cy;
    ld D = bx * cy - by * cx;
    return { (cy * B - by * C) / (2 * D),
             (bx * C - cx * B) / (2 * D) };
}
  
Circle circle_from_3(pt A,pt B,pt C){
    pt I = get_circle_center(B.x - A.x, B.y - A.y,C.x - A.x, C.y - A.y);
    I.x += A.x;
    I.y += A.y;
    return { I, dist(I, A) };
}
  
Circle circle_from_2(pt A,pt B){
    pt C = { (A.x + B.x) / 2.0, (A.y + B.y) / 2.0 };
    return { C, dist(A, B) / 2.0 };
}
  
bool is_valid_circle(Circle c,vector<pt> P){
    for(auto p : P)
        if (!is_inside(c, p))
            return false;
    return true;
}
// requiere el convex hull -> h
//o(h^4 + nlog(n))
/*Circle minimum_enclosing_circle(vector<pt> P){
    int n = (int)P.size();
    if (n == 0) return { { 0, 0 }, 0 };
    if (n == 1) return { P[0], 0 };
    Circle mec = { { 0, 0 }, INF };
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Circle tmp = circle_from_2(P[i], P[j]);
            if (tmp.r < mec.r && is_valid_circle(tmp, P))
                mec = tmp;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {  
                Circle tmp = circle_from_3(P[i], P[j], P[k]);
                if (tmp.r < mec.r && is_valid_circle(tmp, P))
                    mec = tmp;
            }
        }
    }
    return mec;
}*/
// con welzl aparentemente es o(n)
Circle min_circle_trivial(vector<pt> P){
    assert(P.size() <= 3);
    if(P.empty()){
        return {{0,0},0};
    }
    else if(P.size() == 1){
        return {P[0],0};
    }
    else if (P.size() == 2) {
        return circle_from_2(P[0],P[1]);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            Circle c = circle_from_2(P[i], P[j]);
            if (is_valid_circle(c, P))
                return c;
        }
    }
    return circle_from_3(P[0],P[1],P[2]);
}
Circle welzl_helper(vector<pt> P,vector<pt> R, int n){
    // Base case when all points processed or |R| = 3
    if (n == 0 || R.size() == 3) {
        return min_circle_trivial(R);
    }
    int idx = rand() % n;
    pt p = P[idx];
    swap(P[idx], P[n - 1]);
    Circle d = welzl_helper(P,R,n - 1);
    if(is_inside(d, p)) {
        return d;
    }
    R.push_back(p);
    return welzl_helper(P,R,n - 1);
}
Circle welzl(vector<pt> P){
    vector<pt> P_copy = P;
    random_shuffle(P_copy.begin(), P_copy.end());
    return welzl_helper(P_copy,{},P_copy.size());
} 
int main() {
    ll n;
    while(cin >> n){
        if(n == 0) break;
        vector <pt> v(n);
        f(i,0,n) cin>> v[i].x >> v[i].y;
        ld r ; cin >> r;
        //convex_hull(v);
        Circle ans = welzl(v);
        if(ans.r <= r) cout << "The polygon can be packed in the circle."<<endl;
        else cout << "There is no way of packing that polygon." << endl;
    }


} 