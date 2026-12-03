#include<bits/stdc++.h>
using namespace std;
//QQ:3208554058
//bilibili:111268933
//luogu:225671
//codeforces:AsatsukiSakura
#define debug(x) cerr<<#x<<'='<<x<<' '
using ll=long long;
using pii=pair<int,int>;
const ll mod=1e9+7;
const ll inf=0x3f3f3f3f;
const double eps=1e-8;
vector<int>stk={6,2,5,5,4,5,6,3,7,6};
ll iter(int x){
	ll r=0;
	while(x){
		r+=stk[x%10];
		x/=10;
	}
	return r;
}
vector<int>fin(7777,0);
vector<vector<ll>>dp(1001,vector<ll>(7777,0));
ll solve(string s){
	int n=s.length();
	vector<ll>cnt(7777,0);
	int pref=0;
	for(int i=1;i<=s.length();i++){
		for(int d=1/i;d<s[i-1]-'0';d++){
			for(int j=pref+stk[d];j<=7000;j++){
				cnt[j]=(cnt[j]+dp[n-i][j-pref-stk[d]])%mod;
			}
		}
		pref+=stk[s[i-1]-'0'];
	}
	cnt[pref]++;
	for(int i=1;i<n;i++){
		for(int d=1;d<=9;d++){
			for(int j=stk[d];j<=7*i;j++){
				cnt[j]=(cnt[j]+dp[i-1][j-stk[d]])%mod;
			}
		}
	}
	ll ans=0;
	for(int i=0;i<=7000;i++){
		ans=(ans+cnt[i]*fin[i]%mod)%mod;
	}
	return ans;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;cin>>t;
	string a,b;	
	for(int i=1;i<=7000;i++){
		fin[i]=i;
		for(int j=1;j<=9;j++)
			fin[i]=iter(fin[i]);
	}
	dp[0][0]=1;
	for(int i=1;i<=1000;i++){
		for(int d=0;d<=9;d++){
			for(int j=stk[d];j<=7*i;j++){
				dp[i][j]=(dp[i][j]+dp[i-1][j-stk[d]])%mod;
			}
		}
	}
	while(t--){
		cin>>a>>b;
		int sa=0;
		for(char c:a)
			sa+=stk[c-'0'];
		cout<<(solve(b)-solve(a)+fin[sa]+mod)%mod<<'\n';
	}
	return 0;
}
