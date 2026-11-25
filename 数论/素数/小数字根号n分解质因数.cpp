int c[N],p[N];
void divide(int n) {
 cnt = 0;
for(int i = 2; i * i < n; + i) {
if(n % i = 0) {
 p[ + cnt] = i,c[cnt] = 0;
 while(n % i = 0) n /= i,c[cnt] + ;
  }
 }
 if(n > 1)// 如果n是质数
p[ + cnt] = n,c[cnt] = 1;
 for(int i = 1;i < cnt; + i)
  cout < p[i] < "^" < c[i] < endl;
}
