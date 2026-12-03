#include<bits/stdc++.h>
using namespace std;
#define int long long
struct Node{
	int l,r;
	int sum;
	int mx;
};
struct Segtree{
	vector<Node>tree;
	int ls(int x){return x<<1;}
	int rs(int x){return x<<1|1;}
	void build(int x,int l,int r,const vector<int> &a){
		tree[x].l=l;
		tree[x].r=r;
		if(l==r){
			tree[x].sum=a.empty()?0:a[l];
			tree[x].mx=a.empty()?0:a[l];
			return;
		}
		int mid=(l+r)/2;
		build(ls(x),l,mid,a);
		build(rs(x),mid+1,r,a);
		pushup(x);
	}
	Segtree(int n,const vector<int> &a={}){
		tree.resize(4*n+1);
		build(1,1,n,a);
	}
	void pushup(int x){
		tree[x].sum=tree[ls(x)].sum+tree[rs(x)].sum;
		tree[x].mx=max(tree[ls(x)].mx,tree[rs(x)].mx);
	}
	void sqrt(int l,int r,int x=1){
		if(tree[x].mx>1){
			int mid=(tree[x].l+tree[x].r)/2;
			if(tree[x].l==tree[x].r){
				tree[x].sum=tree[x].mx=sqrtl(tree[x].mx);
				return;
			}
			if(l<=mid)
				sqrt(l,r,ls(x));
			if(r>=mid+1)
				sqrt(l,r,rs(x));
			pushup(x);
		}
	}
	int query(int l,int r,int tp,int x=1){
		int ans=0;
		if(l<=tree[x].l&&tree[x].r<=r) 
			if(tp==1)
				return tree[x].mx;
			else
				return tree[x].sum;
		int mid=(tree[x].l+tree[x].r)/2;
		if(l<=mid) 
			if(tp==1)
				ans=max(ans,query(l,r,tp,ls(x)));
			else
				ans+=query(l,r,tp,ls(x));
		if(r>mid)  
			if(tp==1)
				ans=max(ans,query(l,r,tp,rs(x)));
			else
				ans+=query(l,r,tp,rs(x));
		return ans;
	}
};
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,m;
	cin>>n;
	vector<int>a(n+1);
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	cin>>m;
	Segtree sg(n,a);
	for(int i=1;i<=m;i++){
		int op,l,r;
		cin>>op>>l>>r;
		if(op==0){
			if(l>r)swap(l,r);
			sg.sqrt(l,r);
		}
		if(op==1){
			if(l>r)swap(l,r);
			cout<<sg.query(l,r,2)<<'\n';
		}
	}
}
