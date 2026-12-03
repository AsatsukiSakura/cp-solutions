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
const double eps=1e-8;
struct Edge{
	int u,v,w;
};
void solve(){
	int n,m;
	cin>>n>>m;
	vector<ll>dp(n+1,0);
	vector<ll>tmp(n+1,0);
	vector<Edge>edge(m+1);
	for(int i=1;i<=m;i++){
		cin>>edge[i].u>>edge[i].v>>edge[i].w;
	}
	sort(edge.begin()+1,edge.end(),[](const Edge &a,const Edge &b){
		return a.w<b.w;
	});
	vector<int>r;
	for(int i=1;i<=m;i++){
		if(i!=1&&edge[i].w>edge[i-1].w){
			for(int u:r){
				tmp[u]=max(dp[u],tmp[u]);
			}
			r.clear();
		}
		dp[edge[i].u]=max(dp[edge[i].u],tmp[edge[i].v]+edge[i].w);
		r.push_back(edge[i].u);
		dp[edge[i].v]=max(dp[edge[i].v],tmp[edge[i].u]+edge[i].w);
		r.push_back(edge[i].v);
	}
	cout<<*max_element(dp.begin()+1,dp.end())<<'\n';
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}
