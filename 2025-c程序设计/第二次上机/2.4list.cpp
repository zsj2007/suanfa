#include<bits/stdc++.h>
using namespace std;
struct book{
    string name;
    int num;
};
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    list<book>ans;
   
    while(getline(cin,s))
    { auto it=ans.begin();
        while(it!=ans.end()&&it->name!=s)
        {
            it++;
        }
        if(it==ans.end())
        ans.push_back({s,1});
        it->num++;
    }
    ans.sort([](const book&a,const book&b){
        return a.name>b.name;
    });
     for(auto it=ans.begin();it!=ans.end();it++)
     {
        cout<<it->name<<" "<<it->num<<'\n';
     }
return 0;

}