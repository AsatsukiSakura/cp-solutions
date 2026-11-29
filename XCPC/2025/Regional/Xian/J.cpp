#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=300010;
int inf = 1e15;
int a[N];
vector<int> g[N+5];
int dep[N+5],fa[N+5][20],sum[N],ans[N];
int minn1[N],minn2[N];
int dfs(int root,int fno){
//	int minn1=inf,minn2=inf;
	dep[root]=dep[fno]+1;
	fa[root][0]=fno;
	for(int i=1;i<20;i++)
		fa[root][i]=fa[fa[root][i-1]][i-1];
	for(auto v : g[root]){
		if(v == fno)continue;
		int k=dfs(v,root);
		if(k<minn1[root]){
			minn2[root]=minn1[root];
			minn1[root]=k;
		}
		else if(k<minn2[root]){
			minn2[root]=k;
		}
	}
	sum[root]=min(sum[root],minn1[root]+minn2[root]);
	return sum[root];
}
int lca(int u,int v){
	if(dep[u]<dep[v])
		swap(u,v);
	for(int i=19;i>=0;i--)
		if(dep[fa[u][i]]>=dep[v])
			u=fa[u][i];
	if(u==v)
		return u;
	for(int i=19;i>=0;i--)
		if(fa[u][i]!=fa[v][i])
			u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
void find1(int u,int fa,int k){
	ans[u]=k;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==fa)continue;
		if(sum[v]==minn1[u])find1(v,u,k+minn2[u]);
		else{find1(v,u,k+minn1[u]);}	
	}
	return ;
}
void solve(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],dep[i]=0,sum[i]=a[i],minn1[i]=minn2[i]=inf;
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	find1(1,0,0);
	for(int i=1;i<=m;i++){
		int x,y;
		cin>>x>>y;
		if(lca(x,y)!=y)cout<< -1<<"\n";
		else cout<<ans[x]-ans[y]<<"\n";
	}
	return ;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--)solve();
	return 0;
}
