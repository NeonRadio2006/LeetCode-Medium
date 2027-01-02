// Time:- O(nlogn)
// Space:- O(1)
class Solution {
public:
    long long minEnergy(int n, int brightness, vector<vector<int>>& intervals) {
        // Sort the given ranges
        sort(intervals.begin(),intervals.end());
        // tc denotes number of time units covered
        long long tc=0;
        // Start merging intervals
        int l=intervals[0][0];
        int r=intervals[0][1];
        for(int i=1;i<intervals.size();i++){
            int nl=intervals[i][0];
            int nr=intervals[i][1];
            // If this interval can be merged with the previous one then merge it
            if(nl<=r+1){
                r=max(r,nr);
            }
            // Other wise add the length as time unots covered
            else{
                tc+=1LL*(r-l+1);
                l=nl;
                r=nr;
            }
        }
        // Handling the tail case
        tc+=1LL*(r-l+1);
        // Number of nulbs required
        long long b=(brightness+2)/3;
        // Return the final answer
        return (tc*b);
    }
};
