#include<stdio.h>
#include<math.h>
#define INF 0x3f3f3f3f
#define MIN 0x-3f3f3f3f
typedef struct point{
	int x;
	int y;
	
}point;
int n;
point po[200005];
point polef[200005],porig[200005],potemp[200005];
double d[200005];
double dis(int x1,int y1,int x2,int y2);
double min(double a,double b);
int max(int x,int y);
int minn(int x,int y);
double merge_sort(int l, int r) {
    if (l+1 == r) return;
    else if(l==r) return ;
    
    int mid =0 (l + r) / 2;
    merge_sort(l, mid);
    merge_sort(mid + 1, r);
    
    if(l==r)
    {
    	d[l]=INF
	}
    else if(l+1==r)
   {
   	
   d[l]= dis(po[l].x,po[l].y,po[r].x,po[r].y)
   }
   
    int i;
    int m=r-l+1;
    for(i=l;i<=r;i++)
    {
    	potemp[i]=po[i];
	}
    double d1=min(d[l],d[mid+1]);		//?
    int j=max(r,mid-d1);
    int k=minn(l,mid+d1);
	for(i=j;i<=k;i++)               //?
	{
		if(po[i].x-mid<=d1&&po[i].x-mid>=-d1)
		{
			for(int w=i+1;w<=k;w++)
			{
				if(po[w].y-po[w].y<=d1&&po[w].y-po[i].y>=-d1)
				d[i]=min(d[i],dis(po[i].x,po[i].y,po[w].x,po[w].y));
			}
		}
	}
    
   
   
}

int cmp(const void*a,const void*b)
{
	point* a1=(point*)a;
	point* b1=(point*)b;
	if(a1->x>b1->x)
	return 1;
	if(a1->x==b1->x)
	return 0;
	if(a1->x<b1->x)
	return -1;
}
int main()
{
scanf("%d",&n)
int i;
for(i=0;i<n;i++)
{
	scanf("%d %d",&po[i].x,&po[i].y);
}
qsort(po,n,sizeof(point),cmp);

\


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define INF 1e18  // ← 改1：INF 足够大
#define MAXN 200005

typedef struct {
    double x, y;
} Point;

int n;
Point p[MAXN];
Point temp[MAXN];
Point strip[MAXN];

double dis(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double min(double a, double b) {
    return a < b ? a : b;
}

int cmpX(const void* a, const void* b) {
    Point* pa = (Point*)a;
    Point* pb = (Point*)b;
    if (pa->x < pb->x) return -1;
    if (pa->x > pb->x) return 1;
    if (pa->y < pb->y) return -1;
    if (pa->y > pb->y) return 1;
    return 0;
}

double solve(int l, int r) {
    if (l >= r) return INF;
    
    if (l + 1 == r) {
        double d = dis(p[l], p[r]);
        if (p[l].y > p[r].y) {
            Point t = p[l]; p[l] = p[r]; p[r] = t;
        }
        return d;
    }
    
    int mid = (l + r) / 2;
    double midX = p[mid].x;  // ← 归并前保存中线坐标
    
    double d1 = solve(l, mid);
    double d2 = solve(mid + 1, r);
    double d = min(d1, d2);
    
    // 按 y 归并排序
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (p[i].y < p[j].y) temp[k++] = p[i++];
        else temp[k++] = p[j++];
    }
    while (i <= mid) temp[k++] = p[i++];
    while (j <= r) temp[k++] = p[j++];
    for (i = l; i <= r; i++) p[i] = temp[i];
    
    // 收集中线附近点
    int cnt = 0;
    for (i = l; i <= r; i++) {
        if (fabs(p[i].x - midX) <= d) {
            strip[cnt++] = p[i];
        }
    }
    
    // 检查带状区域
    for (i = 0; i < cnt; i++) {
        for (j = i + 1; j < cnt; j++) {
            double dy = strip[j].y - strip[i].y;
            if (dy >= d) break;
            double dist = dis(strip[i], strip[j]);
            if (dist < d) d = dist;
        }
    }
    
    return d;
}

int main() {
    scanf("%d", &n);
    
    int i;
    for (i = 0; i < n; i++) {
        scanf("%lf %lf", &p[i].x, &p[i].y);
    }
    
    qsort(p, n, sizeof(Point), cmpX);
    
    double ans = solve(0, n - 1);
    
    printf("%.4f\n", ans);  // ← 改2：输出 4 位小数
    
    return 0;
}


 
