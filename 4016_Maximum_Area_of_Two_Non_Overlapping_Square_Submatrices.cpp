class Solution {
public:
    bool isPossible(int k,vector<vector<int>>&pref,vector<vector<int>>& mat){
        // Initialize the size of the matirix
        int m=mat.size();
        int n=mat[0].size();
        // Two squares will not overlap horizontally iff the distance between the top-left corners of the two squares are at least at a distance of k
        // Two squares will not overlap vertically iff the distance between the top-left corners of the two squares are at least at a distance of k
        int minR=INT_MAX;
        int minC=INT_MAX;
        int maxR=INT_MIN;
        int maxC=INT_MIN;
        bool found=false;
        // Check every kxk square
        for(int r=0;r+k<=m;r++){
            for(int c=0;c+k<=n;c++){
                // Find the number of 1s in the current square
                int sum=pref[r+k][c+k]-pref[r][c+k]-pref[r+k][c]+pref[r][c];
                // If the current square only contain 1 then
                if(sum==k*k){
                    // Mark found as true
                    found=true;
                    // Update the variables accordingly
                    minR=min(minR,r);
                    minC=min(minC,c);
                    maxR=max(maxR,r);
                    maxC=max(maxC,c);
                }
            }
        }
        // If found is still false then return false
        if(!found){
            return false;
        }
        // If either of the two conditions follows then return true
        if(maxR-minR>=k){
            return true;
        }
        if(maxC-minC>=k){
            return true;
        }
        // Return false at the end
        return false;
    }
    int maxArea(vector<vector<int>>& mat) {
        // Initialize the size of the matrix
        int m=mat.size();
        int n=mat[0].size();
        // 2D prefix sum matrix where pref[r][c] is the number of 1s in the block made of the first r rows and first c columns
        vector<vector<int>>pref(m+1,vector<int>(n+1,0));
        // Standard 2d prefix sum calculation
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                int r=i;
                int c=j;
                pref[r+1][c+1]=mat[r][c]+pref[r][c+1]+pref[r+1][c]-pref[r][c];
            }
        }
        // Apply binary search on every possible k
        // If a square of side length k is possible then every square with side length smaller than k is also possible
        // Hence it is monotonic
        int low=1;
        int high=min(m,n);
        int ans=0;
        while(low<=high){
            int mid=low+(high-low)/2;
            if(isPossible(mid,pref,mat)){
                ans=mid;
                low=mid+1;
            }
            else{
                high=mid-1;
            }
        }
        // Returning the final answer as area of the squares
        return ans*ans;
    }
};
