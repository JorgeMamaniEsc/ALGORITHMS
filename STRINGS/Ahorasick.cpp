#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
using namespace std;

//using namespace __gnu_pbds;
//#define int long long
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
bool dfs(int a,int L,vector<vi>& g,vi& btoa,vi& A,vi& B) {
	if (A[a]!=L) return 0;
	A[a]=-1;
	for (int b:g[a]) if (B[b]==L+1) {
		B[b] = 0;
		if (btoa[b]==-1||dfs(btoa[b],L+1,g,btoa,A,B))
			return btoa[b]=a,1;
	}
	return 0;
}

int hopcroftKarp(vector<vi>& g, vi& btoa) {
	int res = 0;
	vi A(g.size()), B(btoa.size()), cur, next;
	for (;;) {
		fill(all(A), 0);
		fill(all(B), 0);
		cur.clear();
		for (int a : btoa) if(a != -1) A[a] = -1;
		rep(a,0,sz(g),1) if(A[a] == 0) cur.push_back(a);
		for (int lay = 1;; lay++) {
			bool islast = 0;
			next.clear();
			for (int a : cur) for (int b : g[a]) {
				if (btoa[b] == -1) {
					B[b] = lay;
					islast = 1;
				}
				else if (btoa[b] != a && !B[b]) {
					B[b] = lay;
					next.push_back(btoa[b]);
				}
			}
			if (islast) break;
			if (next.empty()) return res;
			for (int a : next) A[a] = lay;
			cur.swap(next);
		}
		rep(a,0,sz(g),1) res += dfs(a, 0, g, btoa, A, B);
	}
}

vi cover(vvi& g, int n, int m) {
	vi match(m, -1);
	int res = hopcroftKarp(g, match);
	vector<bool> lfound(n, true), seen(m);
	for (int it : match) if (it != -1) lfound[it] = false;
	vi q, cover;
	rep(i,0,n,1) if (lfound[i]) q.push_back(i);
	while (!q.empty()) {
		int i = q.back(); q.pop_back();
		lfound[i] = 1;
		for (int e : g[i]) if (!seen[e] && match[e] != -1) {
			seen[e] = true;
			q.push_back(match[e]);
		}
	}
	rep(i,0,n,1) if (!lfound[i]) cover.push_back(i);
	rep(i,0,m,1) if (seen[i]) cover.push_back(n+i);
	return cover;
}

struct AhoCorasick {
    enum{alpha=2,first='a'};
    struct Node{
        int back,next[alpha],start=-1,end=-1,nmatches=0;
        Node(int v){ memset(next,v,sizeof(next));}
    };
    vector<Node> N;
    vi backp;
    void insert(string &s,int j){
        assert(!s.empty());
        int n=0;
        for(char c:s){
            int &m=N[n].next[c-first];
            if(m==-1){
                n=m=sz(N);
                N.emplace_back(-1);
            }else n=m;
        }
        if(N[n].end==-1) N[n].start=j;
        backp.pb(N[n].end);
        N[n].end=j;
        N[n].nmatches++;
    }
    AhoCorasick(vs& pat): N(1,-1){
        N.reserve(10000005);
        backp.reserve(10000005);
        rep(i,0,sz(pat),1) insert(pat[i],i);
        N[0].back=sz(N);
        N.emplace_back(0);

        queue<int> q;
        for(q.push(0);!q.empty();q.pop()){
            int n=q.front(),prev=N[n].back;
            rep(i,0,alpha,1){
                int &ed=N[n].next[i],y=N[prev].next[i];
                if(ed==-1) ed=y;
                else{
                    N[ed].back=y;
                    (N[ed].end==-1?N[ed].end:backp[N[ed].start])=N[y].end;
                    N[ed].nmatches+=N[y].nmatches;
                    q.push(ed);
                }
            }
        }
    }
    vi find(string word){
        int n=0;
        vi res;
        //int count=0;
        for(char c:word){
            n=N[n].next[c-first];
            res.pb(N[n].end);
            //count+=N[n].nmatches
        }
        return res;
    }
    vvi findAll(vs &pat,string word){
        vi r=find(word);
        vvi res(sz(word));
        rep(i,0,sz(word),1){
            int ind=r[i];
            while(ind!=-1){
                res[i-sz(pat[ind])+1].pb(ind);
                ind=backp[ind];
            }
        }
        return res;
    }
};

void xdxd(){
    int n;cin>>n;
    vs ma(n);
    rep(i,0,n,1) cin>>ma[i];
    AhoCorasick ac(ma);
    vvi ady(n);
    rep(i,0,n,1){
        vi r=ac.find(ma[i]);
        vb ok(n,false);
        for(int x:r){
            int j=x;
            while(j!=-1&&!ok[j]){
                ok[j]=true;
                j=ac.backp[j];
            }
        }
        rep(j,0,n,1) if(i!=j&&ok[j]) ady[i].pb(j);
    }
    vi owo=cover(ady,n,n);
    vb ok1(n,false),ok2(n,false);
    vi ans;
    for(int x: owo){
        if(x>=n){
            x-=n;
            ok2[x]=true;
        }
        else ok1[x]=true;
    }
    rep(i,0,n,1) if(!ok1[i]&&!ok2[i]) ans.pb(i);
    cout<<sz(ans)<<endl;
    for(int x:ans) cout<<x+1<<" ";
    cout<<endl;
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
