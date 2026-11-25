#include<iostream>
#include<string>
#include<vector>
#include<unordered_set>
using namespace std;
unordered_set<string> stand={
    "H","HE","LI","BE","B","C","N","O","F","NE",
"NA","MG","AL","SI","P","S","CL","AR","K","CA"

};
vector<string> ready;
int main()
{
    string s;
    cin>>s;
    ready.push_back(s);
    int flag=1;
    int i=0;
    int len=s.size();
    string tmp1,tmp2;
    while(i<len)
    {
        int tmp=0;
        tmp1=s.substr(i,1);
        if(i<len-1)
        {
            tmp2=s.substr(i,2);
        }
        if(stand.count(tmp1)==1)
            tmp=1;
            if(stand.count(tmp2)==1)
            tmp=2;
        if(tmp==0)
        {cout<<"NO"<<endl;
return 0;
    }
    if(tmp==1)
    i+=1;
    if(tmp==2)
    i+=2;                //贪心在这里不成立，举个例子：SILICON，SI和L都在stand里，如果先匹配SI就会剩下LICON无法匹配了，所以应该先匹配长度更长的字符串

}
 cout<<"YES"<<endl;
return 0;
}

