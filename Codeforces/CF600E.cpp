#include<bits/stdc++.h>
using namespace std;
//QQ:3208554058
//bilibili:111268933
//luogu:225671
//codeforces:AsatsukiSakura
#define debug(x) cerr<<#x<<'='<<x<<' '
using ll=long long;
using pii=pair<int,int>;
const ll mod=998244353;
const ll inf=0x3f3f3f3f;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin>>n;
	vector<int>col(n+1);
	vector<ll>ans(n+1,0);
	vector<int>cnt(n+1,0);
	vector<vector<int>>adj(n+1);
	for(int i=1;i<=n;i++){
		cin>>col[i];
	}
	for(int i=1;i<=n-1;i++){
		int x,y;
		cin>>x>>y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	vector<int>sz(n+1,0),fa(n+1,0);
	vector<int>heavy(n+1,0);
	auto dfs1=[&](auto &&self,int p,int u)->void{
		sz[u]=1;
		fa[u]=p;
		for(int v:adj[u]){
			if(v==p)continue;
			self(self,u,v);
			sz[u]+=sz[v];
			if(sz[v]>sz[heavy[u]])
				heavy[u]=v;
		}
	};
	dfs1(dfs1,0,1);
	int mx=0;
	ll sum=0;
	auto addcol=[&](int c){
		cnt[c]++;
		if(cnt[c]>mx){
			mx=cnt[c];
			sum=c;
		}else if(cnt[c]==mx)
			sum+=c;
	};
	auto calc=[&](auto &&self,int p,int u,int val)->void{
		if(val==1)
			addcol(col[u]);
		else cnt[col[u]]--;
		for(int v:adj[u]){
			if(v==p)continue;
			self(self,u,v,val);
		}
	};
	auto dfs2=[&](auto &&self,int p,int u)->void{
		for(int v:adj[u]){
			if(v==p||v==heavy[u])
				continue;
			self(self,u,v);
		}
		if(heavy[u]){
			self(self,u,heavy[u]);
		}
		for(int v:adj[u]){
			if(v==p||v==heavy[u])
				continue;
			calc(calc,u,v,1);			
		}
		addcol(col[u]);
		ans[u]=sum;
		if(p!=0&&heavy[p]!=u){
			calc(calc,p,u,-1);
			mx=0;
			sum=0;
		}
	};
	dfs2(dfs2,0,1);
	for(int i=1;i<=n;i++)
		cout<<ans[i]<<' ';
	return 0;
}
