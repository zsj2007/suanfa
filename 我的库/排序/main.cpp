#include<bits/stdc++.h>
#include"bubble_sort.hpp"
using namespace std;
struct node{
    int idx;
    string s;
};
int main()
{
    vector<node> arr = {{2, "Tom"}, {1, "Jack"}, {3, "Bob"}};
    bubble_sort_free(arr.begin(),arr.end(),[](const node& a,const node& b)
{
    return a.idx<b.idx;
});
for(auto& t:arr)
 cout<<t.idx<<""<<t.s<<endl;
 return 0;



}
