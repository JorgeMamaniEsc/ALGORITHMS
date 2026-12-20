#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define endl '\n'
#define all(x) (x).begin(),(x).end()
#define rall(x) (X).rbegin(),(x).rend()
#define sz(x) (int)(x).size()
#define pb push_back

const int inf=2000000000;

struct segtree{

    int n;
    vector<ll> tree;
    segtree(int nn){
        n=nn+1;
        tree.assign(4*n+1,0ll);
    }

    ll merge(ll a,ll b){
        return a+b;
    }
    void build(int u,int l,int r,vector<ll> &v){
        if(l==r){
            tree[u]=v[l];
            return;
        }
        int mid=(l+r)/2;
        build(2*u,l,mid,v);
        build(2*u+1,mid+1,r,v);
        tree[u]=merge(tree[2*u],tree[2*u+1]);
    }
    ll qry(int u,int l,int r,int ql,int qr){
        if(ql>qr) return 0ll;
        if(l>=ql&&r<=qr) return tree[u];
        if(ql>r||qr<l) return 0ll;
        int mid=(r+l)/2;
        return merge(qry(2*u,l,mid,ql,qr),qry(2*u+1,mid+1,r,ql,qr));
    }
    void upd(int u,int l,int r,int idx,ll x){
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

const int mx=500001;
void solve(){
    int n,q;cin>>n>>q;
    vector<ll> su(mx),fre(mx)   ,v(n+1);
    for(int i=1;i<n+1;i++){
        cin>>v[i];
        int x=v[i];
        fre[x]++;
        su[x]+=x;
    }
    segtree st1(mx),st2(mx);
    st1.build(1,0,mx-1,su);
    st2.build(1,0,mx-1,fre);
    while(q--){
        int op;cin>>op;
        if(op==1){
            int idx,x;cin>>idx>>x;
            st2.upd(1,0,mx-1,v[idx],-1);
            st1.upd(1,0,mx-1,v[idx],-v[idx]);
            v[idx]=x;
            st2.upd(1,0,mx-1,v[idx],1);
            st1.upd(1,0,mx-1,v[idx],v[idx]);
            continue;
        }
        ll ans=0;
        int l,r;cin>>l>>r;
        ans=st1.qry(1,0,mx-1,l,r);
        ans+=st2.qry(1,0,mx-1,0,l-1)*l;
        ans+=st2.qry(1,0,mx-1,r+1,mx-1)*r;
        cout<<ans<<endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.precision(10);
    cout<<fixed;
    int tt=1;
    //cin>>tt;
    while(tt--) solve();
    return 0;
}