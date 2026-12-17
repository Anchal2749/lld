
#include <iostream>
#include<vector>
using namespace std;

bool isPlant(vector<int>v,int n){
    if(v.size()<n){
        return false;
    }
    
    int sz = v.size();
    int curr = 0;
    int prev = -1;
    
    while(curr<=sz){
        
        if(n==0){
            return true;
        }
        if(prev != 1 && curr != 1){
            n--;
            prev++;
            curr++;
        }
    }
    return false;
}

int main()
{
    
    int n;
    cin>>n;
    int sz;
    cin>>sz;
    vector<int>v(sz);
    
    for(int i=0; i<sz; i++){
        int val;
        cin>>val;
        v.push_back(val);
    }
    bool st = isPlant(v,n);
    return st;
    
    std::cout<<"Hello World";

    return 0;
}