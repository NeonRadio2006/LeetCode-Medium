// 1.First Approach
// Time:- O(nlogn)
// Space:- O(n)
// AC
class Solution {
public:
    int minLights(vector<int>& lights) {
        // Initialize the length of the given input array
        int n=lights.size();
        // Denotes the ranges which are already illuminated before adding extra bulbs
        vector<pair<int,int>>illuminatedRanges;
        for(int i=0;i<n;i++){
            if(lights[i]==0){
                continue;
            }
            int l=max(0,i-lights[i]);
            int r=min(n-1,i+lights[i]);
            illuminatedRanges.push_back({l,r});
        }
        sort(illuminatedRanges.begin(),illuminatedRanges.end());
        // Merging overlapping ranges
        vector<pair<int,int>>mergedRanges;
        for(auto [s,e]:illuminatedRanges){
            if(mergedRanges.empty()||s>mergedRanges.back().second+1){
                mergedRanges.push_back({s,e});
            }
            else{
                mergedRanges.back().second=max(mergedRanges.back().second,e);
            }
        }
        // Initialize answer with 0
        // prevEnd denotes ending index of previous merged interval. Starts with -1 initially as we have not processed any intervals yet
        int ans=0,prevEnd=-1;
        for(auto [s,e]:mergedRanges){
            // gs is the start index of the non-illuminated range
            int gs=prevEnd+1;
            // ge is the end index of the non-illuminated range
            int ge=s-1;
            // If this is a valid range then:-
            if(gs<=ge){
                // Determine the length of the non-illuminated range
                int l=ge-gs+1;
                // As each extra bulb illuminated 3 positions, we need extra of ceil(l/3) bulbs to illuminate range of length l
                ans+=(l+2)/3;
            }
            // Update the end index of the latest processed interval
            prevEnd=e;
        }
        // Edge Case:- If there is non-illuminated range at the end 
        if(prevEnd<n-1){
            int l=n-prevEnd-1;
            ans+=(l+2)/3;
        }
        // Return the final answer
        return ans;
    }
};
// 2.Second Approach
// Time:- O(n)
// Space:- O(n)
class Solution {
public:
    int minLights(vector<int>& lights) {
        // Initialize the length of the given input array
        int n=lights.size();
        // Difference array
        vector<int>diff(n+1,0);
        // Mark coverage of existing lights
        for(int i=0;i<n;i++){
            if(lights[i]==0){
                continue;
            }
            int l=max(0,i-lights[i]);
            int r=min(n-1,i+lights[i]);
            diff[l]++;
            diff[r+1]--;
        }
        // Calculate uncovered segments
        int coverage=0;
        int ans=0;
        int len=0;
        for(int i=0;i<n;i++){
            coverage+=diff[i];
            if(coverage==0){
                len++;
            }
            else{
                ans+=(len+2)/3;
                len=0;
            }
        }
        // Handle the last uncovered segment
        ans+=(len+2)/3;
        // Return the final answer
        return ans;
    }
};
