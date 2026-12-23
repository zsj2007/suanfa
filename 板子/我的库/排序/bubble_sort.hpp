#ifndef BUBBLE_SORT_HPP
#define BUBBLE_SORT_HPP
#include<algorithm>
template<typename T>
void bubble_sort_up(T a[],int n)
{
    bool ok;
    for(int i=0;i<n-1;i++)
    {
        ok=false;
        for(int j=0;j<n-1-i;j++)
        {
            if(a[j]>a[j+1])
            {
                std::swap(a[j],a[j+1]);
                ok=true;
        }

    }
    if(!ok)
    break;



}}
template<typename T>//每次定义函数都需要
void bubble_sort_down(T a[],int n)
{
    bool ok;
    for(int i=0;i<n-1;i++)
    {
        ok=false;
        for(int j=0;j<n-1-i;j++)
        {
            if(a[j]<a[j+1])
            {
                std::swap(a[j],a[j+1]);
                ok=true;
        }

    }
    if(!ok)
    break;



}}

template<typename lterator,typename Cmp>
void bubble_sort_free(lterator l,lterator r,Cmp cmp)//尾迭代器指向最后一个元素的后一个位置
{
    bool ok;
    for(auto i=l;l!=r;i++)
    {
        ok=false;
        for(auto j=l;next(j)!=r;j++)
        {
            if(cmp(*j,*next(j)))
            {
                std::swap(*j,*next(j));//next(j)取j的下一个，但是不移动j;

                ok=true;
            }
        }
        if(!ok)
        {
            break;
        }
    }
}


#endif
