// 1.Brute Force
// Time:- O(n²)
// Space:- O(1)
// TLE
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        // Initialize the size of nums
        int n=nums.size();
        // Initialize answer with n
        // Every single size subarray is valid
        long long ans=n;
        // Check for every subarray
        for(int i=0;i<n;i++){
            int g=nums[i];
            int a=nums[i];
            for(int j=i+1;j<n;j++){
                g=gcd(g,nums[j]);
                a=a&nums[j];
                // Increment the answer if gcd and bitwise and of this subarray are equal
                if(g==a){
                    ans++;
                }
            }
        }
        // Return the final answer
        return ans;
    }
};
// 2.Better 
// Time:- O(nlogn*log²M) [M is maximum element in nums]
// Space:- O(log n + log M)
// AC
class Solution {
public:
    long long find(int l,int r,vector<int>&nums){
        // Base Case:- Every subarray of size 1 is a valid subarray that is needed to be counted
        if(l==r){
            return 1;
        }
        // Find the middle index
        int m=l+(r-l)/2;
        // Find the number of valid subarrays that totally lies in nums[l...m]
        long long leftAns=find(l,m,nums);
        // Find the number of valid subarrays that totally lies in nums[m+1...r]
        long long rightAns=find(m+1,r,nums);
        // Find the number of valid subarrays that contains both nums[m] and nums[m+1]
        long long mergeAns=0;
        // {{Bitwise AND,GCD}, number of times this pair of bitwise AND and GCD has occured}
        vector<pair<pair<int,int>,long long>>leftCount;
        vector<pair<pair<int,int>,long long>>rightCount;
        leftCount.reserve(64);
        rightCount.reserve(64);
        // As AND is non-increasing in nature, same values occurs in one sequence because if once the value of AND decreases then it will never increase
        // This implies on both moving from left-to-rightand right-to-left
        // Hence we will just compare the currAnd with the AND at the back
        // Calculating for left half
        int currAnd=nums[m],currGcd=nums[m];
        for(int i=m;i>=l;i--){
            currAnd&=nums[i];
            currGcd=gcd(currGcd,nums[i]);
            pair<int,int>p={currAnd,currGcd};
            if(!leftCount.empty()&&leftCount.back().first==p){
                leftCount.back().second++;
            }
            else{
                leftCount.push_back({p,1});
            }
        }
        // Calculating for right half
        currAnd=nums[m+1];
        currGcd=nums[m+1];
        for(int i=m+1;i<=r;i++){
            currAnd&=nums[i];
            currGcd=gcd(currGcd,nums[i]);
            pair<int,int>p={currAnd,currGcd};
            if(!rightCount.empty()&&rightCount.back().first==p){
                rightCount.back().second++;
            }
            else{
                rightCount.push_back({p,1});
            }
        }
        // As both AND and GCD can only be of 30 bits, AND and GCD both can change only of maximum of 30 times which limits the size of both the maps to ~60
        // Hence this nested produces close to ~3600 operations which is just constant
        for(auto& [leftPair,leftFreq]:leftCount){
            for(auto& [rightPair,rightFreq]:rightCount){
                // Calculate the bitwise AND and Gcd of the combined subarray formed
                int mergeAnd=leftPair.first&rightPair.first;
                int mergeGcd=gcd(leftPair.second,rightPair.second);
                // If the ayre valid
                if(mergeAnd==mergeGcd){
                    // Then add every possible pairing to the answer
                    mergeAns+=(leftFreq*rightFreq);
                } 
            }
        }
        // Return the final answer for num[l...r]
        return leftAns+mergeAns+rightAns;
    }
    long long countSubarrays(vector<int>& nums) {
        return find(0,nums.size()-1,nums);
    }
};
// 3.Best 
// Time:- O(nlogM) [M is maximum element in nums]
// Space:- O(log M)
// AC
class Solution {
public:
    long long countSubarrays(vector<int>& nums) {
        long long ans=0;
        // {{Bitwise AND,GCD},count} for all subarrays ending at previous index
        vector<pair<pair<int,int>,long long>>prev;
        vector<pair<pair<int,int>,long long>>curr;
        prev.reserve(64);
        curr.reserve(64);
        // For every element in the array
        for(int x:nums){
            // Empty curr
            curr.clear();
            // Extend all the subarrays ending at previous index by appending x
            for(auto& [p,freq]:prev){
                pair<int,int>nextP={p.first&x,gcd(p.second,x)};
                if(!curr.empty()&&curr.back().first==nextP){
                    curr.back().second+=freq;
                }
                else{
                    curr.push_back({nextP,freq});
                }
            }
            // Add the subarray of size 1 which only contains x
            pair<int,int>size1={x,x};
            if(!curr.empty()&&curr.back().first==size1){
                curr.back().second+=1;
            }
            else{
                curr.push_back({size1,1});
            }
            // Calculate number of valid subarrays ending at this index and add it to the answer
            for(auto& [p,freq]:curr){
                if(p.first==p.second){
                    ans+=freq;
                }
            }
            // Move curr into prev without copying (O(1) pointer swap)
            prev.swap(curr);
        }
        // Returning the final answer
        return ans;
    }
};
