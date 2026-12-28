class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        // Initialize the size of nums
        int n=nums.size();
        // mn denotes the minimum element in nums
        int mn=INT_MAX;
        // mx denotes the maximum element in nums
        int mx=INT_MIN;
        // totalSum denotes sum of all elements in nums
        long long totalSum=0;
        // Calculate mn,mx and totalSum
        for(int i=0;i<n;i++){
            mn=min(mn,nums[i]);
            mx=max(mx,nums[i]);
            totalSum+=(long long)nums[i];
        }
        // If k is lesser than the mn OR k is greater than totalSum we can directly return nums as it is as any rearrangement of nums would be valid
        if(k<mn||k>totalSum){
            return nums;
        }
        // If k is equal to totalSum then it is not possible as for any rearrangement the sum of the largest prefix(that is the whole array) will always be totalSum
        // If all elements of the array are equal and equal to k as well then also it is not possible 
        if(k==totalSum||(k==mn&&k==mx)){
            return {};
        }
        // Sort nums in ascending order
        sort(nums.begin(),nums.end());
        // currSum denotes prefix sum till index i
        long long currSum=0;
        // Traverse through the sorted array
        for(int i=0;i<n;i++){
            // If including this element make currSum equal to k then we can't include it
            if(currSum+nums[i]==k){
                // If this ith element is not the maximum element then we can replace this with any bigger element making the usm greater than k
                // And as alll elements are +ve, once the sum becomes greater than k then it can not be take down
                if(nums[i]<nums[n-1]){
                    // Find the next greater element
                    int j=i+1;
                    while(j<n&&nums[i]==nums[j]){
                        j++;
                    }
                    // Swap it with this element
                    swap(nums[i],nums[j]);
                }
                // If this is the maximum element then we have to replace this with a smaller element
                else{
                    // FInd the first smaller element
                    int j=i-1;
                    while(j>=0&&nums[i]==nums[j]){
                        j--;
                    }
                    // If ther is no smaller element or this is the last index of the array then it is not possible
                    if(j<0||i>=n-1){
                        return {};
                    }
                    // Swap that smaller element with the next element of this element
                    swap(nums[j],nums[i+1]);
                }
                // Now we have got a valid rearrangement so immediately return it
                return nums;
            }
            // If including this element does not make currSum equal to k then just continue adding
            currSum+=nums[i];
        }
        // Return the final rearrangement 
        return nums;
    }
};
