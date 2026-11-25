#include<bits/stdc++.h>
using namespace std;
# define M 2000*75+5
int tire[M][26];
int word[M];
string s;
int pos,ans;
int n;
void insert(string s)
{
    int u=0;
    int len=s.length();
    
    for(int i=0;i<len;i++)
    {
        int tmp=s[i]-'a';
        if(trie[u][tmp]==0)
        {
            trie[u][tmp]=++pos;
        }//trie[u][tmp]指的是u号节点如果有字母‘tmp’子节点，这个子节点的编号
        u=trie[u][tmp];
            

        
        
    }
    word[u]++;
}

bool find(string s)
{
    int u=0;
    int len=s.length();
    for(int i=0;i<len;i++)
    {
        int tmp=s[i]-'a';
        if(trie[u][tmp]==0)
        {
            return 0;
        }
        u=trie[u][tmp];
    }
    if(word[u]!=1)
    return 1;
    else
    return 0;

}