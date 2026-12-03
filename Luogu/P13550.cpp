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
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	map<int,int>cnt;
	cin>>n;
	vector<int>a(n+1),pre(n+1,inf);
	for(int i=1;i<=n;i++){
		cin>>a[i];
		pre[i]=min(pre[i-1],a[i]);
		if(pre[i]<a[i])cnt[a[i]]++;
	}
	ll ans=1;
	for(auto &[x,c]:cnt){
		ans=ans*(c+1)%mod;
	}
	cout<<ans<<'\n';
	return 0;
}
