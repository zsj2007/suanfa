#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, k;
    cin >> n >> k;
    
    vector<int> arr(n);
    for(int i = 0; i < n; i++)
        cin >> arr[i];
    
    // 第 k 小（0开始）
    nth_element(arr.begin(), arr.begin() + k, arr.end());
    
    cout << arr[k] << endl;
    
    return 0;
}

#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n,k;
	cin>>n>>k;
	vector<int>arr(n);
	for(int i=0;i<n;i++)
	cin>>arr[i];
	nth_element(arr.begin(),arr.begin()+k,arr.end());
	cout<<arr[k]<<endl;
	return 0;
 } 
