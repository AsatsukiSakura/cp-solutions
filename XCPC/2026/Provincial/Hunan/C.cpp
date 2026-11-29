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
void solve(){
	int n,b;
	cin>>n>>b;
	string s;
	cin>>s;
	s=' '+s;
	int cnt=0;
	struct node{
		int id,val;
	};
	int l0=1,r0=n;
	while(l0<=n&&s[l0]=='0')l0++;
	while(r0>=1&&s[r0]=='0')r0--;
	if(l0==n+1&&r0==0){
		cout<<0<<'\n';
		return;
	}
	vector<node>a;
	for(int i=l0;i<=r0;i++){
		if(s[i]!=s[i-1]){
			a.push_back({(int)a.size(),cnt});
			cnt=1;
		}else cnt++;
	}
	a.push_back({(int)a.size(),cnt});
	int m=a.size()-1;
	vector<int>l(m+1,0),r(m+1,m+1);
	auto cmp=[](const node &x,const node &y){
		return x.val>y.val;
	};
	priority_queue<node,vector<node>,decltype(cmp)>pq(cmp);
	vector<int>vis(n+1,0);
	auto del=[&](int x){
		vis[x]=1;
		if(l[x]>=1)r[l[x]]=r[x];
		if(r[x]<=m)l[r[x]]=l[x];
	};	
	for(int i=1;i<=m;i++){
		l[i]=i-1;
		r[i]=i+1;
		pq.push(a[i]);
	}
	int cur=0;
	cnt=0;
	while(!pq.empty()){
		node u=pq.top();
		pq.pop();
		if(vis[u.id])continue;
		if(cur+u.val>b)break;
		cur+=u.val;
		if(l[u.id]>=1&&r[u.id]<=m){	
			a[u.id].val*=-1;
			a[u.id].val+=a[l[u.id]].val;
			a[u.id].val+=a[r[u.id]].val;
			pq.push(a[u.id]);
			del(l[u.id]),del(r[u.id]);
		}else{
			if(l[u.id]>=1)del(l[u.id]);
			if(r[u.id]<=m)del(r[u.id]);
			del(u.id);
		}
		cnt++;
	}
	cout<<(m+1)/2-cnt<<'\n';
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}
