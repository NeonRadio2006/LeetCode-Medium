// 1.Binary Search Approach
// Time:- O((n+m)logn)
// Space:- O(n)
// AC
class Solution {
public:
    int minPenalty(int period, vector<int>& lights, vector<int>& arrivalTime) {
        // Initialize the size of both the input arrays
        int n=arrivalTime.size();
        int m=lights.size();
        // As we have to calculate arrivalTime[j]%period repeatedly
        // So we can just modify our orignal input array
        for(int i=0;i<n;i++){
            arrivalTime[i]=(arrivalTime[i]%period);
        }
        // Sorting the modified input array in ascending order
        sort(arrivalTime.begin(),arrivalTime.end());
        // Pre Calculating period-r
        // As now arrivalTime array is in ascending order, this array will be in descending order
        vector<int>periodMinusR(n,0);
        for(int i=0;i<n;i++){
            periodMinusR[i]=period-arrivalTime[i];
        }
        // Initialize the answer with INT_MAX
        int ans=INT_MAX;
        // For every light count the penalty
        for(int i=0;i<m;i++){
            int ansForThisLight=0;
            // Initialize low and high pointer
            int low=0,high=n-1;
            // We need the first index in modifed arrivalTime array where the entry is >= lights[i]
            while(low<=high){
                // Calculate mid
                int mid=low+(high-low)/2;
                if(arrivalTime[mid]<lights[i]){
                    low=mid+1;
                }
                else{
                    // Store this as the answer
                    ansForThisLight=periodMinusR[mid];
                    high=mid-1;
                }
            }
            // Take the minimum with the answer
            ans=min(ans,ansForThisLight);
        }
        // Return the final answer
        return ans;
    }
};
// 2.Optimized Approach
// Time:- O(n+m)
// Space:- O(1)
// AC
class Solution {
public:
    int minPenalty(int period, vector<int>& lights, vector<int>& arrivalTime) {
        // Initialize the size of both the input arrays
        int n=arrivalTime.size();
        int m=lights.size();
        // Find the light with longest green duration
        int mx=*max_element(lights.begin(),lights.end());
        // Initialize the answer with 0
        int ans=0;
        for(int i=0;i<n;i++){
            // Calculate r
            int r=arrivalTime[i]%period;
            // If r is bigger than the green duration than we have to waith period-r seconds
            if(r>=mx){
                ans=max(ans,period-r);
            }
        }
        // Returning the fianl answer
        return ans;
    }
};
