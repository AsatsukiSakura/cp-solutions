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
	vector<int>ans(n+1,0),cnt(n+1,0);
	vector<vector<int>>adj(n+1);
	for(int i=1;i<=n-1;i++){
		int x,y;
		cin>>x>>y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	for(int i=1;i<=n;i++){
		cin>>col[i];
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
	int tot=0;
	auto calc=[&](auto &&self,int p,int u,int val)->void{
		cnt[col[u]]+=val;
		if(cnt[col[u]]==0)tot--;
		if(val==1&&cnt[col[u]]==1)tot++;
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
		cnt[col[u]]++;
		if(cnt[col[u]]==1)
			tot++;
		ans[u]=tot;
		if(p!=0&&heavy[p]!=u){
			calc(calc,p,u,-1);
		}
	};
	dfs2(dfs2,0,1);
	int m;
	cin>>m;
	while(m--){
		int q;
		cin>>q;
		cout<<ans[q]<<'\n';
	}
	return 0;
}
