// 1.Approach 1
// Time:- O(n)
// Space:- O(n)
// AC
class Solution {
public:
    int countGoodRotations(vector<int>& nums) {
        // Initialize size of input array
        int n=nums.size();
        // Initialize an empty array of size n to store prefix sums 
        vector<long long>prefixSum(n,0);
        // Calculate prefix sums
        prefixSum[0]=(long long)nums[0];
        for(int i=1;i<n;i++){
            prefixSum[i]=(long long)prefixSum[i-1]+nums[i];
        }
        // The elements between l and h (inclusive) will denote the left half after some amount of rotations despite whether l<h or l>=h
        // Like a sliding window
        int l=0,h=((n/2)-1);
        // Total sum of all the elements
        long long total=prefixSum[n-1];
        // Initialize the answer with 0
        int ans=0;
        // Denotes the sum of the elements which are being rotated
        long long prevSum=0;
        // Traverse l from 0 to n-1
        while(l<n){
            // Find the sum of elements which are in left half currently
            long long currSumOfLeftHalf=prefixSum[h]-prevSum;
            // Determining whether the sum of left half is strictly greater than the sum of right half
            if(currSumOfLeftHalf>0){
                if(2*currSumOfLeftHalf>total){
                    ans++;
                }
            }
            else{
                if(2*abs(currSumOfLeftHalf)<total){
                    ans++;
                }
            }
            // Shifting the window
            prevSum=prefixSum[l];
            l++;
            h=(h+1)%n;
        }
        // Return the final answer
        return ans;
    }
};
// 2.Approach 2
// Time:- O(n)
// Space:- O(1)
// AC
class Solution {
public:
    int countGoodRotations(vector<int>& nums) {
        // Initialize size of input array
        int n=nums.size();
        // Total sum of all the elements
        long long total=0;
        for(int i=0;i<n;i++){
            total+=nums[i];
        }
        // The elements between l and h (inclusive) will denote the left half after some amount of rotations despite whether l<h or l>=h
        // Like a sliding window
        int l=0,h=((n/2)-1);
        long long currSumOfLeftHalf=0;
        for(int i=0;i<=h;i++){
            currSumOfLeftHalf+=nums[i];
        }
        // Initialize the answer with 0
        int ans=0;
        // Denotes the sum of the elements which are being rotated
        long long prevSum=0;
        // Traverse l from 0 to n-1
        while(l<n){
            // Find the sum of elements which are in left half currently
            // Determining whether the sum of left half is strictly greater than the sum of right half
            if(2*currSumOfLeftHalf>total){
                ans++;
            }
            // Shifting the window
            currSumOfLeftHalf-=nums[l];
            l++;
            h=(h+1)%n;
            currSumOfLeftHalf+=nums[h];
        }
        // Return the final answer
        return ans;
    }
};
