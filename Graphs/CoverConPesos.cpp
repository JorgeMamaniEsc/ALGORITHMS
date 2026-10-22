#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
using namespace std;

//using namespace __gnu_pbds;
#define int long long
#define rep(i,a,b,c) for(int i=a;i<b;i+=c)
#define nrep(i,a,b,c) for(int i=a;i>=b;i-=c)
#define dbg(x) cerr<<#x<<" = "<<(x)<<endl
#define raya cerr<<" ====================== "<<endl
#define vi vector<int>
#define vd vector<long double>
#define vvd vector<vd>
#define vvvd vector<vvd>
#define vs vector<string>
#define vc vector<char>
#define vvc vector<vector<char>>
#define vvi vector<vector<int>>
#define vvvi vector<vector<vector<int>>>
#define vb vector<bool>
#define vp vector<pair<int,int>>
#define vvp vector<vp>
#define pb push_back
#define sz(v) ((int)(v).size())
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define endl '\n'
#define i128 __int128
#define pii pair<int,int>
#define pi 3.14159265358979323846
#define sq2 (sqrt(2.0))
#define ld long double
#define vmp vector<map<int,int>>
#define ll long long
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;

//template <typename T>
//using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
const ld eps=1e-9;
const int MOD=998244353;
//const int MOD=1000000007;
//const int MOD=1000003;
//const int inf=100000000000000;
const int inf=1000000000000000000LL;

int mpv1(int b,int e){
    int s=1;
    while(e>0){
        if(e&1) s=(s*b);
        b=(b*b);
        e>>=1;
    }
    return s;
}
int mp(int b,int e){
    int s=1;
    while(e>0){
        if(e&1) s=(s*b)%MOD;
        b=(b*b)%MOD;
        e>>=1;
    }
    return s;
}

int dx[4]={1,-1,0,0};
int dy[4]={0,0,1,-1};
char mov[4]={'D','U','R','L'};

const pii no={-1,-1};
//const pii no={-inf,-inf};

int lcm(int a,int b){
    return a/__gcd(a,b)*b;
}
int sgn(int x){
    if(x==0) return 0;
    return (x<0?-1:1);
}

struct Dinic {
    struct Edge {
        int to, rev;
        ll c, oc;
        ll flow() { return max(oc - c, 0LL); } // if you need flows
    };
    vi lvl, ptr, q;
    vector<vector<Edge>> adj;
    Dinic(int n) : lvl(n), ptr(n), q(n), adj(n) {}
    void addEdge(int a, int b, ll c, ll rcap = 0) {
        adj[a].push_back({b, sz(adj[b]), c, c});
        adj[b].push_back({a, sz(adj[a]) - 1, rcap, rcap});
    }
    ll dfs(int v, int t, ll f) {
        if (v == t || !f) return f;
        for (int& i = ptr[v]; i < sz(adj[v]); i++) {
            Edge& e = adj[v][i];
            if (lvl[e.to] == lvl[v] + 1)
            if (ll p = dfs(e.to, t, min(f, e.c))) {
                e.c -= p, adj[e.to][e.rev].c += p;
                return p;
            }
        }
        return 0;
    }
    ll calc(int s, int t) {
        ll flow = 0; q[0] = s;
        rep(L,0,31,1) do { // ’ int L=30’ maybe fas te r for random data
            lvl = ptr = vi(sz(q));
            int qi = 0, qe = lvl[s] = 1;
            while (qi < qe && !lvl[t]) {
                int v = q[qi++];
                for (Edge e : adj[v])
                if (!lvl[e.to] && e.c >> (30 - L)) q[qe++] = e.to, lvl[e.to] = lvl[v] + 1;
            }
        while (ll p = dfs(s, t, LLONG_MAX)) flow += p;
        } while (lvl[t]);
        return flow;
    }
    bool leftOfMinCut(int a) { return lvl[a] != 0; }
};

void xdxd(){
    int n,k;cin>>n>>k;
    vi w(n),g(n),ni(n);
    rep(i,0,n,1) cin>>w[i]>>g[i]>>ni[i];
    vi ones;
    rep(i,0,n,1) if(g[i]==1) ones.pb(i);
    int mx=200005;
    vi oka(mx,true);
    oka[0]=oka[1]=false;
    rep(i,2,mx,1) if(oka[i]) rep(j,i*i,mx,i) oka[j]=false;
    vp aris;
    rep(i,0,n,1){
        if(g[i]==1||g[i]&1) continue;
        rep(j,0,n,1){
            int a=g[i],b=g[j];
            if(!oka[a+b]) continue;
            aris.pb({i,j});
        }
    }
    auto ok=[&](int x)->bool {
        set<int> mal;
        vi ord;
        int mx=-1,idx=-1;
        for(int i:ones){
            if(ni[i]>x) continue;
            if(w[i]>mx){
                mx=w[i];
                idx=i;
            }
        }
        Dinic dc(n+10);
        int s=n+3,t=n+4,to=0;
        for(int i:ones) if(ni[i]<=x&&i!=idx) mal.insert(i);
        for(auto [u,v]:aris){
            if(ni[u]>x||ni[v]>x||mal.count(u)||mal.count(v)) continue;
            dc.addEdge(u,v,inf);
        }
        rep(i,0,n,1){
            if(ni[i]>x||mal.count(i)) continue;
            to+=w[i];
            if(g[i]%2==0)dc.addEdge(s,i,w[i]);
            else dc.addEdge(i,t,w[i]);
        }
        return (to-dc.calc(s,t))>=k;
    };
    int l=0,r=inf;
    while(r-l>1){
        int mid=(r+l)/2;
        if(ok(mid)) r=mid;
        else l=mid;
    }
    cout<<(r==inf?-1:r)<<endl;
}



signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.precision(10);
	cout<<fixed;
    int tt=1;
    //cin>>tt;
    while(tt--){
        xdxd();
    }
    return 0;
}
