#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll people[500005];
int op,id,score;
multiset<ll>p;
int main()
{
    memset(people,-1,sizeof(people));
    int q;
    cin>>q;
    ll score_sum=0;
    ll people_sum=0;
    while(q>0)

    {
        cin>>op;
        if(op==1)
        {
            cin>>id>>score;
        
        if(people[id]==-1)
        {p.insert(score);
            score_sum+=score;
            people_sum+=1;}

        else{
            score_sum-=people[id];
            score_sum+=score;
            auto it=p.find(people[id]);
                    p.erase(it);
                    p.insert(score);
        }
        people[id]=score;
        
    }
            if(op==2)
            {
                cin>>id;
                cout<<people[id]<<endl;

            }
            if(op==3)
            {
                cin>>id;
                ll tmp=people[id];
                if(tmp!=-1)
                {
                    score_sum-=people[id];
                    people_sum-=1;
                    auto it=p.find(tmp);
                    p.erase(it);
                    people[id]=-1;
                  
                }
            }

            if(op==4)
            {
                if(!p.empty())
                {
                    ll max=*p.rbegin();
                    cout<<max<<endl;
                }
                else{
                    cout<<"-1"<<endl;
                }
            }
            if(op==5)
            {
                if(!p.empty())
                {
                    ll min=*p.begin();
                    cout<<min<<endl;
                }
                else{
                    cout<<"-1"<<endl;
                }
            }
            if(op==6)
            {
                if(people_sum<=0)
                cout<<"0"<<endl;
                else{
                    ll ans=score_sum/people_sum;
                    cout<<ans<<endl;
                }
            }
            q--;
        }
        return 0;
}