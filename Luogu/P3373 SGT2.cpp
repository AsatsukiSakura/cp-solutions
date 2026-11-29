#include<bits/stdc++.h>
using namespace std;
#define int long long
struct Node{
	int l,r;
	int sum;
	int lazyadd,lazymul;
	//(val*sum)+add
};
struct Segtree{
	vector<Node>tree;
	int mod;
	int ls(int x){return x<<1;}
	int rs(int x){return x<<1|1;}
	void build(int x,int l,int r,const vector<int> &a){
		tree[x].l=l;
		tree[x].r=r;
		tree[x].lazyadd=0;
		tree[x].lazymul=1;
		if(l==r){
			tree[x].sum=a.empty()?0:a[l]%mod;
			return;
		}
		int mid=(l+r)/2;
		build(ls(x),l,mid,a);
		build(rs(x),mid+1,r,a);
		pushup(x);
	}
	Segtree(int n,int m,const vector<int> &a={}){
		mod=m;
		tree.resize(4*n+1);
		build(1,1,n,a);
	}
	void pushup(int x){
		tree[x].sum=tree[ls(x)].sum+tree[rs(x)].sum;
		tree[x].sum%=mod;
	}
	void apply(int x,int k,int c){
		k%=mod,c%=mod;
		tree[x].sum=tree[x].sum*c%mod;
		tree[x].sum+=(tree[x].r-tree[x].l+1)*k;
		tree[x].sum%=mod;
		tree[x].lazyadd=(tree[x].lazyadd*c+k)%mod;
		tree[x].lazymul=(tree[x].lazymul*c)%mod;
	}
	void pushdown(int x){
		if(tree[x].lazyadd==0&&tree[x].lazymul==1)return;
		apply(ls(x),tree[x].lazyadd,tree[x].lazymul);
		apply(rs(x),tree[x].lazyadd,tree[x].lazymul);
		tree[x].lazyadd=0;
		tree[x].lazymul=1;
	}
	void update(int l,int r,int k,int tp,int x=1){
		if(tp==2){
			if(l<=tree[x].l&&tree[x].r<=r) 
				return apply(x,k,1);
		}else{
			if(l<=tree[x].l&&tree[x].r<=r) 
				return apply(x,0,k);
		}
		pushdown(x);
		int mid=(tree[x].l+tree[x].r)/2;
		if(l<=mid) 	
			update(l,r,k,tp,ls(x));
		if(r>mid)  
			update(l,r,k,tp,rs(x));
		pushup(x);
	}
	int query(int l,int r,int x=1){
		int ans=0;
		if(l<=tree[x].l&&tree[x].r<=r) 
			return tree[x].sum;
		pushdown(x);
		int mid=(tree[x].l+tree[x].r)/2;
		if(l<=mid) 
			ans+=query(l,r,ls(x)),ans%=mod;
		if(r>mid)  
			ans+=query(l,r,rs(x)),ans%=mod;
		return ans%mod;
	}
};
signed main(){
	int n,q,m;
	cin>>n>>q>>m;
	vector<int>a(n+1);
	for(int i=1;i<=n;i++)
		cin>>a[i];
	Segtree sg(n,m,a);
	for(int i=1;i<=q;i++){
		int op;
		cin>>op;
		if(op<=2){
			int x,y,k;
			cin>>x>>y>>k;
			sg.update(x,y,k,op);
		}
		if(op==3){
			int x,y;
			cin>>x>>y;
			cout<<sg.query(x,y)<<'\n';
		}
	}
}
