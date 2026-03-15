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
//fin convex;
// Ax + By + C = 0;
struct line { 
    ld a, b, c; 
    line(){}
    line(ld _a,ld _b,ld _c) : a(_a),b(_b),c(_c){}
    /*line(pt p1,pt p2){
        a = p2.y - p1.y;
        b = p1.x - p2.x;
        c = (p1.y * p2.x) - (p1.x*p2.y);
    }*///no probado
};//convierte los dos puntos en su ecuacion
line pointsToLine(pt p1,pt p2) {
    line l;
    if (p1.x == p2.x){
        l.a = 1.0;
        l.b = 0.0;
        l.c = -p1.x;
    }
    else {
        l.a = -(p1.y - p2.y) / (p1.x - p2.x);
        l.b = 1.0;
        l.c = -(l.a * p1.x) - p1.y;
    }
    return l;
}
// si tienen la misma ecuacion de la recta
bool areSame(line l1, line l2){
    return (fabs(l1.a - l2.a) < EPS && fabs(l1.b - l2.b) < EPS
            && fabs(l1.c - l2.c) < EPS);
}
// para usar esto en solucion de dos ecuaciones el coef de Y tiene que ser 0 o 1;
bool areIntersected(line l1, line l2, pt &p) {
    // paralelos -> mismo a y b
    if (fabs(l1.a - l2.a) < EPS && fabs(l1.b - l2.b) < EPS) return false;
    // resuelvo x ,y 
    p.x = (l2.b * l1.c - l1.b * l2.c) / (l2.a * l1.b - l1.a * l2.b);
    if (fabs(l1.b) > EPS)
        p.y = -(l1.a * p.x + l1.c);
    else
        p.y = -(l2.a * p.x + l2.c);
    return true;
}
ld dist(pt p1,pt p2){
    return sqrt((p1.x - p2.x) * (p1.x - p2.x)  + (p1.y - p2.y) * (p1.y - p2.y));
}
//distancia punto linea generada por AB guardado en C
ld distToLine(pt p, pt A, pt B, pt &c) {
    pt Ap = p-A, AB = B-A;
    ld u = dot(Ap, AB) / (AB.x*AB.x+AB.y*AB.y);
    c = pt(A.x + AB.x*u,A.y + AB.y*u);
    return dist(p, c);
}
//distancia punto segmento(AB) guardado en C
ld distToLineSegment(pt p, pt A, pt B, pt &c) {
    pt Ap = p-A ,AB = B-A;
    ld u = dot(Ap, AB) / (AB.x*AB.x+AB.y*AB.y);
    if (u < 0.0) {
        c = pt(A.x, A.y);
        return dist(p, A);
    }
    if (u > 1.0) {
        c = pt(B.x, B.y);
        return dist(p, B);
    }
    return distToLine(p,A,B,c);
}
// si son colineales chekeo que p3 esta en medio de p1 y p2
bool isOnSegment(pt p1, pt p2, pt p3){
    if (dist(p1, p3) - EPS <= dist(p1, p2) && dist(p2, p3) - EPS <= dist(p1, p2)) return true;
    return false;
}
//rectagiulo p1-> p2(left-top , right-bottom)
bool isInsideRectangle(pt p1,pt p2,pt p3){
    if (p3.x <= max(p1.x, p2.x) && p3.x >= min(p1.x, p2.x)
        && p3.y <= max(p1.y, p2.y) && p3.y >= min(p1.y, p2.y))
        return true;
    return false;
}
int main() {
    ll tc ; cin >> tc;
    while(tc--){
        pt linea[2],rect[4];
        cin >> linea[0].x >> linea[0].y;
        cin >> linea[1].x >> linea[1].y;
        cin >> rect[0].x >> rect[0].y;
        cin >> rect[2].x >> rect[2].y;
        rect[1] = rect[0]; rect[3] = rect[2];
        rect[1].x = rect[2].x;
        rect[3].x = rect[0].x; 
        bool ok = false;
        if(isInsideRectangle(rect[0],rect[2],linea[0]) ||
            isInsideRectangle(rect[0],rect[2],linea[1]) ){
            cout << "T" << endl;continue;
        }
        line linea1  = pointsToLine(linea[0],linea[1]);
        pt punto;
        f(i,0,4){
            line recta = pointsToLine(rect[i],rect[(i+1)%4]);
            if(areSame(recta,linea1)){
                if(isOnSegment(linea[0],linea[1],rect[i])
                    || isOnSegment(linea[0],linea[1],rect[(i+1)%4]) ){ok = true;break;}
            }
            if(areIntersected(recta,linea1,punto)){
                if(isOnSegment(rect[i],rect[(i+1)%4],punto)
                    && isOnSegment(linea[0],linea[1],punto) ){ok = true;break;}
            }
        }
        if(ok) cout << "T"<< endl;
        else cout << "F" << endl;
    }

} 