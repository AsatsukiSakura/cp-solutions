#include<bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int long long
const int inf=1e17;
void solve(){
	string s;
	cin>>s;
	int cnt=0;
	for(int i=0;i<=(int)s.size()-2;i++)
		if(s[i]==s[i+1])cnt++;
	if(cnt==0)cout<<(int)s.size()-2<<'\n';
	else cout<<(int)s.size()-1<<'\n';
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
}
