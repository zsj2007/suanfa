#include<bits/stdc++.h>
using namespace std;   




const int N=2e5+100;
typedef long long ll;
const ll inf=1e18;//定义无穷 

class Segment_Tree{
	public:
		void init(int n,int *a){
			ndcnt=rt=0;
			this->n=n;
			memset(ls,0,sizeof(ls));
			memset(rs,0,sizeof(rs));
			return build(rt,1,n,a);
		}//指定大小，传入初始值 

		void modify(int l,int r,int x){
			return modify(rt,1,n,l,r,x);
		}

		ll query_sum(int l,int r){
			return query_sum(rt,1,n,l,r);
		}
		ll query_max(int l,int r){
			return query_max(rt,1,n,l,r);
		}
	private:
		int ls[N<<1],rs[N<<1],rt,ndcnt,n;
		ll tag[N<<1],sum[N<<1],val[N<<1];

		void pushup(int o){
			sum[o]=sum[ls[o]]+sum[rs[o]];
			val[o]=max(val[ls[o]],val[rs[o]]);
		}

		void pushdown(int o,int l,int r){
			int mid=(l+r)>>1;

			tag[ls[o]]+=tag[o];
			sum[ls[o]]+=tag[o]*(mid-l+1);
			val[ls[o]]+=tag[o];

			tag[rs[o]]+=tag[o];
			sum[rs[o]]+=tag[o]*(r-mid);
			val[rs[o]]+=tag[o];

			tag[o]=0;
		}

		void build(int &o,int l,int r,int *a){
			if (!o) o=++ndcnt;

			tag[o]=sum[o]=0;
			val[o]=-inf; 

			if (l==r){
				sum[o]=val[o]=a[l];
				return;
			}

			int mid=(l+r)>>1;
			build(ls[o],l,mid,a);
			build(rs[o],mid+1,r,a);

			return pushup(o);
		}//初始化，建立线段树 

		void modify(int o,int l,int r,int p,int q,int x){
			if (p<=l&&r<=q){
				sum[o]+=1ll*x*(r-l+1);
				val[o]+=x;
				tag[o]+=x;

				return;
			}

			if (tag[o]) pushdown(o,l,r);

			int mid=(l+r)>>1;
			if (p<=mid) modify(ls[o],l,mid,p,q,x);
			if (mid<q) modify(rs[o],mid+1,r,p,q,x);

			return pushup(o);
		}//给 [p,q] 间的数都加上 x 

		ll query_sum(int o,int l,int r,int p,int q){
			if (p<=l&&r<=q) return sum[o];

			if (tag[o]) pushdown(o,l,r);

			int mid=(l+r)>>1;ll res=0;
			if (p<=mid) res+=query_sum(ls[o],l,mid,p,q);
			if (mid<q) res+=query_sum(rs[o],mid+1,r,p,q);

			return res;
		}//求 [p,q] 的和 

		ll query_max(int o,int l,int r,int p,int q){
			if (p<=l&&r<=q) return val[o];

			if (tag[o]) pushdown(o,l,r);

			int mid=(l+r)>>1;ll res=-inf;
			if (p<=mid) res=max(res,query_max(ls[o],l,mid,p,q));
			if (mid<q) res=max(res,query_max(rs[o],mid+1,r,p,q));

			return res;
		}//求 [p,q] 的最大值 
};
int n,m;
int a[N];
Segment_Tree T;

int main()
{
 scanf("%d%d",&n,&m);
    for (int i=1;i<=n;i++) 
    scanf("%d",&a[i]);
   
    T.init(n,a);
    while (m--){
        int op,l,r,x;
        scanf("%d%d%d",&op,&l,&r);
        if (op==1) 
        {
            scanf("%d",&x);
            T.modify(l,r,x);
        }
        else if(op==2) 
        printf("%lld\n",T.query_sum(l,r));
        else 
        printf("%lld\n",T.query_max(l,r));

}
    return 0;
}