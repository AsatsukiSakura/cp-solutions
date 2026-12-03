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
	cin>>n;
	vector<int>l(n+1,0),p(n+1,0);
	for(int i=1;i<=n;i++)
		cin>>l[i]>>p[i];
	if(l[n]>n){cout<<"-1\n";return 0;}
	vector<ll>dp(l[n]+1,inf<<32);
	dp[1]=0;
	for(int i=1;i<n;i++){
		for(int j=min(i,l[n]-1);j>=1;j--){
			if(j>=l[i])
				dp[j+1]=min(dp[j+1],dp[j]+p[i]);
		}
	}
	cout<<(dp[l[n]]+p[n]>=(inf<<32)?-1:dp[l[n]]+p[n])<<'\n';
	return 0;
}
