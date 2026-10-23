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
    int n;cin>>n;
    vvi ady(n);
    int mx=30000;
    vi v(n);
    vb ok(mx,true);
    rep(i,2,mx,1) if(ok[i]) rep(j,i*i,mx,i) ok[j]=false;
    rep(i,0,n,1) cin>>v[i];
    rep(i,0,n,1) rep(j,0,n,1) if(v[i]%2==0&&ok[v[i]+v[j]]) ady[i].pb(j);
    Dinic dc(n+3);
    int s=n,t=n+1;
    rep(i,0,n,1){
        if(v[i]&1) dc.addEdge(i,t,2);
        else dc.addEdge(s,i,2);
        for(int j:ady[i]){
            dc.addEdge(i,j,1);
        }
    }
    int m=dc.calc(s,t);
    if(m!=n){
        cout<<"Impossible"<<endl;
        return;
    }
    vvi adj(n);
    rep(i,0,n,1){
        if(v[i]&1) continue;
        for(auto xd:dc.adj[i]){
            if(xd.c==0&&xd.to<n) adj[i].pb(xd.to),adj[xd.to].pb(i);
        }
    }
    vb vis(n,false);
    vvi ans;
    vi ord;
    auto dfs=[&](auto &&self,int u)->void {
        vis[u]=true;
        ord.pb(u);
        for(int v:adj[u]) if(!vis[v]) self(self,v);
    };
    rep(i,0,n,1){
        if(vis[i]) continue;
        dfs(dfs,i);
        ans.pb(ord);
        ord.clear();
    }
    cout<<sz(ans)<<endl;
    for(auto vec:ans){
        cout<<sz(vec)<<" ";
        for(int x:vec) cout<<x+1<<" ";
        cout<<endl;
    }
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
