// Time:- O(n)
// Space:- O(1)
// AC
class Solution {
public:
    const long long MOD=1e9+7;
    int minAdjacentSwaps(vector<int>& nums, int a, int b) {
        // cnt1 denotes the number of elements encountered till now which belongs to second part
        // cnt2 denotes the number of elements encountered till now which belongs to third part
        long long cnt1=0,cnt2=0;
        // Initialize answer with 0
        long long ans=0;
        for(int x:nums){
            // If a number belongs to first part then it have to cross every element of second and third part before it
            if(x<a){
                ans=(ans+cnt1+cnt2)%MOD;
            }
            // If a number belongs to second part then it have to cross every element of third part before it
            else if(x<=b){
                ans=(ans+cnt2)%MOD;
                cnt1++;
            }
            // Have to do nothing if x belongs to third part
            else{
                cnt2++;
            }
        }
        // Return the final answer
        return (int)ans;
    }
};
