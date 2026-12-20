#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define endl '\n'
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
const int inf=2000000000;

struct node{
    int a,b,c,d,ca,cb,cc,cd;
};


struct segtree{
    int n;
    vector<int> tree;
    segtree(int nn){
        n=nn+1;
        tree.assign(4*n+1,0);
    }
    int merge(int a,int b){
        return a+b;
    }
    void build(int u,int l,int r){
        if(l==r){
            tree[u]=0;
            return;
        }
        int mid=(l+r)/2;
        build(2*u,l,mid);
        build(2*u+1,mid+1,r);
        tree[u]=merge(tree[2*u],tree[2*u+1]);
    }
    int qry(int u,int l,int r,int ql,int qr){
        if(ql>qr) return 0;
        if(l>=ql&&r<=qr) return tree[u];
        if(ql>r||qr<l) return 0;
        int mid=(r+l)/2;
        return merge(qry(2*u,l,mid,ql,qr),qry(2*u+1,mid+1,r,ql,qr));
    }

    void upd(int u,int l,int r,int idx,int x){
        if(l==r){
            tree[u]+=x;
            return;
        }
        int mid=(l+r)/2;
        if(idx<=mid) upd(2*u,l,mid,idx,x);
        else upd(2*u+1,mid+1,r,idx,x);
        tree[u]=merge(tree[2*u],tree[2*u+1]);
    }


};
using pll=pair<ll,ll>;
const int N=200000;
vector<vector<int>> ady(N);

struct DSU{
    int m;
    vector<int> parent;
    vector<vector<int>> nodes;
    DSU(int n){
        m=n;
        parent.resize(n);
        iota(all(parent),0);
        nodes.resize(n);
        for(int i=0;i<n;i++){
            nodes[i]={i};
        }
    }

    int find(int x){
        return parent[x];
    }

    int size(int x){
        return sz(nodes[find(x)]);
    }

    bool g(int u,int v){
        auto it=lower_bound(all(ady[u]),v);
        return it!=ady[u].end()&&(*it)==v;
    }

    bool f(int u,int v){
        if(sz(ady[v])<sz(nodes[u])*11){
            for(int k:ady[v]) if(parent[k]==u) return true;
            return false;
        }
        for(int k:nodes[u]) if(g(v,k)) return true;
        return false;
    }

    void kill(int c){
        c=find(c);
        if(sz(nodes[c])<=1) return;
        m+=sz(nodes[c])-1;
        auto xd=nodes[c];
        for(int u:xd){
            parent[u]=u;
            nodes[u]={u};
        }
    }
    void unite(int a, int b){
        bool ok=(a==b);
        a=find(a);
        b=find(b);
        if(a==b) {
            return;
        }
        if(size(a)<size(b)) swap(a,b);
        for(int u:nodes[b]){
            if(f(a,u)){
                kill(a);
                kill(b);
                return;
            }
        }
        m--;
        for(int u:nodes[b]) nodes[a].pb(u),parent[u]=a;
        nodes[b].clear();

    }

    void go(){
        cout<<m<<endl;
    }
};

void solve(){
    int n,m,q;cin>>n>>m>>q;
    for(int i=0;i<m;i++){
        int a,b;cin>>a>>b;
        a--;b--;
        ady[a].pb(b);
        ady[b].pb(a);
    }
    for(int i=0;i<n;i++) sort(all(ady[i]));
    DSU dsu(n);
    while(q--){
        int a,b;cin>>a>>b;
        a--;b--;
        dsu.unite(a,b);
        dsu.go();
    }
    for(int i=0;i<n;i++) ady[i].clear();
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.precision(10);
    cout<<fixed;
    int tt=1;
    cin>>tt;
    while(tt--) solve();
    return 0;
}
