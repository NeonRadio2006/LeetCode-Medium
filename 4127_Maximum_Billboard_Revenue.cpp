// 1.Recursive Approach
// Time:- O(n*3ⁿ)
// Space:- O(n)
// TLE
class Solution {
public:
    long long find(int i,int n,int prevCity,int digitized,int gap,int boost,vector<int>&positions,vector<int>&revenue){
        // Returning 0 for invalid indexes
        if(i>=n){
            return 0;
        }
        // Option 1:- Skip this current city
        long long skip=find(i+1,n,prevCity,digitized,gap,boost,positions,revenue);
        // Option 2:- Build a normal billboard in this city
        long long normalBillboard=0;
        // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city 
        if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
            // j denotes the index of the next city
            int j=i;
            // Increment j untill there is atleast a distance of 'gap' between this and the next city
            while(j<n&&positions[j]-positions[i]<gap){
                j++;
            }
            // Compute the cost of making a normal billboard in this city
            normalBillboard=revenue[i]+find(j,n,i,digitized,gap,boost,positions,revenue);
        }
        // Option 3:- Build a digitial billboard in this city
        long long digitalBillboard=0;
        // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
        if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
            // j denotes the index of the next city
            int j=i;
            // Increment j untill there is atleast a distance of '2*gap' between this and the next city
            while(j<n&&positions[j]-positions[i]<2*gap){
                j++;
            }
            // Compute the cost of making a digital billboard in this city
            digitalBillboard=1LL*boost*revenue[i]+find(j,n,i,1,gap,boost,positions,revenue);
        }
        // Return the maximum of all the 3 choices
        return max({skip,normalBillboard,digitalBillboard});
    }
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=positions.size();
        return find(0,n,-1,0,gap,boost,positions,revenue);
    }
};
// 2.Improved Recursive Approach
// Time:- O(logn*3ⁿ)
// Space:- O(n)
// TLE
class Solution {
public:
    long long find(int i,int n,int prevCity,int digitized,int gap,int boost,vector<int>&positions,vector<int>&revenue){
        // Returning 0 for invalid indexes
        if(i>=n){
            return 0;
        }
        // Option 1:- Skip this current city
        long long skip=find(i+1,n,prevCity,digitized,gap,boost,positions,revenue);
        // Option 2:- Build a normal billboard in this city
        long long normalBillboard=0;
        // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city 
        if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
            // j denotes the index of the next city
            // Using lower_bound instead of while loop
            int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+gap)-positions.begin();
            // Compute the cost of making a normal billboard in this city
            normalBillboard=revenue[i]+find(j,n,i,digitized,gap,boost,positions,revenue);
        }
        // Option 3:- Build a digitial billboard in this city
        long long digitalBillboard=0;
        // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
        if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
            // j denotes the index of the next city
            // Using lower_bound instead of while loop
            int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+2*gap)-positions.begin();
            // Compute the cost of making a digital billboard in this city
            digitalBillboard=1LL*boost*revenue[i]+find(j,n,i,1,gap,boost,positions,revenue);
        }
        // Return the maximum of all the 3 choices
        return max({skip,normalBillboard,digitalBillboard});
    }
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=positions.size();
        return find(0,n,-1,0,gap,boost,positions,revenue);
    }
};
// 3.Memoized Approach
// Time:-O(n³)
// Space:-O(n² + n) [n² for the dp array and n for recursion stack]
// TLE
class Solution {
public:
    long long find(int i,int n,int prevCity,int digitized,int gap,int boost,vector<int>&positions,vector<int>&revenue,vector<vector<vector<long long>>>&dp){
        // Returning 0 for invalid indexes
        if(i>=n){
            return 0;
        }
        // Checking if the particular state is already computed(Memoization)
        if(prevCity!=-1&&dp[i][prevCity][digitized]!=-1){
            return dp[i][prevCity][digitized];
        }
        // Option 1:- Skip this current city
        long long skip=find(i+1,n,prevCity,digitized,gap,boost,positions,revenue,dp);
        // Option 2:- Build a normal billboard in this city
        long long normalBillboard=0;
        // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city 
        if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
            // j denotes the index of the next city
            int j=i;
            // Increment j untill there is atleast a distance of 'gap' between this and the next city
            while(j<n&&positions[j]-positions[i]<gap){
                j++;
            }
            // Compute the cost of making a normal billboard in this city
            normalBillboard=revenue[i]+find(j,n,i,digitized,gap,boost,positions,revenue,dp);
        }
        // Option 3:- Build a digitial billboard in this city
        long long digitalBillboard=0;
        // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
        if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
            // j denotes the index of the next city
            int j=i;
            // Increment j untill there is atleast a distance of '2*gap' between this and the next city
            while(j<n&&positions[j]-positions[i]<2*gap){
                j++;
            }
            // Compute the cost of making a digital billboard in this city
            digitalBillboard=1LL*boost*revenue[i]+find(j,n,i,1,gap,boost,positions,revenue,dp);
        }
        // Store the maximum of all the 3 choices in an ans variable
        long long ans=max({skip,normalBillboard,digitalBillboard});
        // Check if this the first city or not
        // If not then store this answer and also return it
        if(prevCity!=-1){
            return dp[i][prevCity][digitized]=ans;
        }
        // If this the first city then just return the answer directly
        return ans;
    }     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=positions.size();
        vector<vector<vector<long long>>>dp(n,vector<vector<long long>>(n,vector<long long>(2,-1)));
        return find(0,n,-1,0,gap,boost,positions,revenue,dp);
    }
};
// 4.Improved Memoized Approach
// Time:-O(n²logn)
// Space:-O(n² + n) [n² for the dp array and n for recursion stack]
// TLE
class Solution {
public:
    long long find(int i,int n,int prevCity,int digitized,int gap,int boost,vector<int>&positions,vector<int>&revenue,vector<vector<vector<long long>>>&dp){
        // Returning 0 for invalid indexes
        if(i>=n){
            return 0;
        }
        // Checking if the particular state is already computed(Memoization)
        if(prevCity!=-1&&dp[i][prevCity][digitized]!=-1){
            return dp[i][prevCity][digitized];
        }
        // Option 1:- Skip this current city
        long long skip=find(i+1,n,prevCity,digitized,gap,boost,positions,revenue,dp);
        // Option 2:- Build a normal billboard in this city
        long long normalBillboard=0;
        // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city 
        if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
            // j denotes the index of the next city
            // Using lower_bound instead of while loop
            int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+gap)-positions.begin();
            // Compute the cost of making a normal billboard in this city
            normalBillboard=revenue[i]+find(j,n,i,digitized,gap,boost,positions,revenue,dp);
        }
        // Option 3:- Build a digitial billboard in this city
        long long digitalBillboard=0;
        // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
        if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
            // j denotes the index of the next city
            // Using lower_bound instead of while loop
            int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+2*gap)-positions.begin();
            // Compute the cost of making a digital billboard in this city
            digitalBillboard=1LL*boost*revenue[i]+find(j,n,i,1,gap,boost,positions,revenue,dp);
        }
        // Store the maximum of all the 3 choices in an ans variable
        long long ans=max({skip,normalBillboard,digitalBillboard});
        // Check if this the first city or not
        // If not then store this answer and also return it
        if(prevCity!=-1){
            return dp[i][prevCity][digitized]=ans;
        }
        // If this the first city then just return the answer directly
        return ans;
    }     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=positions.size();
        vector<vector<vector<long long>>>dp(n,vector<vector<long long>>(n,vector<long long>(2,-1)));
        return find(0,n,-1,0,gap,boost,positions,revenue,dp);
    }
};
// 5.Tabulated Approach
// Time:-O(n³)
// Space:-O(n²) [n² for the dp array]
// TLE
class Solution {
public:     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        // Initialize the number of cities
        int n=positions.size();
        // Initialize an empty dp vector
        vector<vector<vector<long long>>>dp(n+1,vector<vector<long long>>(n+1,vector<long long>(2,0)));
        // Starting from i=n-1 down to 0
        for(int i=n-1;i>=0;i--){
            // Starting prevCity from -1
            // For ease of storing, the nth index denotes prevCity=-1
            for(int prevCity=-1;prevCity<i;prevCity++){
                // digitized can be 0 or 1
                for(int digitized=0;digitized<=1;digitized++){
                    // Checking if the prevCity is -1 or not
                    int prev=prevCity;
                    if(prev==-1){
                        prev=n;
                    }
                    // Option 1:- Skip this current city
                    long long skip=dp[i+1][prev][digitized];
                    // Option 2:- Build a normal billboard in this city
                    long long normalBillboard=0;
                    // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city
                    if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
                        // j denotes the index of the next city
                        int j=i;
                        // Increment j untill there is atleast a distance of 'gap' between this and the next city
                        while(j<n&&positions[j]-positions[i]<gap){
                            j++;
                        }
                        // Compute the cost of making a normal billboard in this city
                        normalBillboard=revenue[i]+dp[j][i][digitized];
                    }
                    // Option 3:- Build a digitial billboard in this city
                    long long digitalBillboard=0;
                    // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
                    if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
                        // j denotes the index of the next city
                        int j=i;
                        // Increment j untill there is atleast a distance of '2*gap' between this and the next city
                        while(j<n&&positions[j]-positions[i]<2*gap){
                            j++;
                        }
                        // Compute the cost of making a digital billboard in this city
                        digitalBillboard=1LL*boost*revenue[i]+dp[j][i][1];
                    }
                    // Store the maximum of all the 3 choices in an ans variable
                    long long ans=max({skip,normalBillboard,digitalBillboard});
                    // Store the answer for this state in the dp array
                    dp[i][prev][digitized]=ans;
                }
            }
        }
        // Return the final array
        return dp[0][n][0];
    }
};
// 6.Improved Tabulated Approach
// Time:-O(n²logn)
// Space:-O(n²) [n² for the dp array]
// TLE
class Solution {
public:     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        // Initialize the number of cities
        int n=positions.size();
        // Initialize an empty dp vector
        vector<vector<vector<long long>>>dp(n+1,vector<vector<long long>>(n+1,vector<long long>(2,0)));
        // Starting from i=n-1 down to 0
        for(int i=n-1;i>=0;i--){
            // Starting prevCity from -1
            // For ease of storing, the nth index denotes prevCity=-1
            for(int prevCity=-1;prevCity<i;prevCity++){
                // digitized can be 0 or 1
                for(int digitized=0;digitized<=1;digitized++){
                    // Checking if the prevCity is -1 or not
                    int prev=prevCity;
                    if(prev==-1){
                        prev=n;
                    }
                    // Option 1:- Skip this current city
                    long long skip=dp[i+1][prev][digitized];
                    // Option 2:- Build a normal billboard in this city
                    long long normalBillboard=0;
                    // We can build a normal billboard in this city if this is the first city OR the last city in which a billboard was built is atleast 'gap' distance before this city
                    if(prevCity==-1||positions[i]-positions[prevCity]>=gap){
                        // j denotes the index of the next city
                        // Using lower_bound instead of while loop
                        int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+gap)-positions.begin();
                        // Compute the cost of making a normal billboard in this city
                        normalBillboard=revenue[i]+dp[j][i][digitized];
                    }
                    // Option 3:- Build a digitial billboard in this city
                    long long digitalBillboard=0;
                    // A digital billboard can only be built iff there exist no digital billboard in any city before this city AND the last city with a billboard is atleast '2*gap' distance before this city
                    if(digitized==0&&(prevCity==-1||positions[i]-positions[prevCity]>=2*gap)){
                        // j denotes the index of the next city
                        // Using lower_bound instead of while loop
                        int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+2*gap)-positions.begin();
                        // Compute the cost of making a digital billboard in this city
                        digitalBillboard=1LL*boost*revenue[i]+dp[j][i][1];
                    }
                    // Store the maximum of all the 3 choices in an ans variable
                    long long ans=max({skip,normalBillboard,digitalBillboard});
                    // Store the answer for this state in the dp array
                    dp[i][prev][digitized]=ans;
                }
            }
        }
        // Return the final array
        return dp[0][n][0];
    }
};
// 7.Better Approach
// Time:-O(nlogn)
// Space:-O(n)
// AC
class Solution {
public:     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        // Initialize the number of cities
        int n=positions.size();
        // prefix[i]=max revenue from citites [0,...,i-1] using only normal billboards
        vector<long long>prefix(n+1,0);
        for(int i=0;i<n;i++){
            // Find the largest valid index using upper_bound
            int j=upper_bound(positions.begin(),positions.begin()+i,positions[i]-gap)-positions.begin();
            // Then we have 2 options for this city
            long long skip=prefix[i];
            long long take=revenue[i]+prefix[j];
            // Take maximum of these 2 choices
            prefix[i+1]=max(skip,take);
        }
        // suffix[i]=max revenue from cities [i,...,n-1] using only normal billboards
        vector<long long>suffix(n+1,0);
        for(int i=n-1;i>=0;i--){
            // Find the smallest valid index using lower_bound
            int j=lower_bound(positions.begin()+i,positions.end(),positions[i]+gap)-positions.begin();
            // Then we have 2 options for this city
            long long skip=suffix[i+1];
            long long take=revenue[i]+suffix[j];
            // Take the maximum of these 2 choices
            suffix[i]=max(skip,take);
        }
        // Now we have the option to not build even a single digital billboard
        // So answer for this case will be:-
        long long ans=prefix[n];
        // Now we will consider each city as probable candidate for having a digital billboard
        for(int i=0;i<n;i++){
            // Find the largest valid index using upper_bound
            int left=upper_bound(positions.begin(),positions.begin()+i,positions[i]-2*gap)-positions.begin();
            // Find the smallest valid index using lower_bound
            int right=lower_bound(positions.begin()+i,positions.end(),positions[i]+2*gap)-positions.begin();
            // Compute the total cost if we build a digital billboard in this city
            long long total=prefix[left]+(1LL*boost*revenue[i])+suffix[right];
            // Take the appropriate answer
            ans=max(ans,total);
        }
        // Return the final answer
        return ans;
    }
};
// 8.Optimized Approach
// Time:-O(n)
// Space:-O(n)
// AC
class Solution {
public:     
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        // Initialize the number of cities
        int n=positions.size();
        // prefix[i]=max revenue from citites [0,...,i-1] using only normal billboards
        vector<long long>prefix(n+1,0);
        // j denotes largest valid index
        int j=0;
        for(int i=0;i<n;i++){
            while(j<i&&positions[i]-positions[j]>=gap){
                j++;
            }
            // Store this index
            int prev=j;
            // Then we have 2 options for this city
            long long skip=prefix[i];
            long long take=revenue[i]+prefix[prev];
            // Take maximum of these 2 choices
            prefix[i+1]=max(skip,take);
        }
        // suffix[i]=max revenue from cities [i,...,n-1] using only normal billboards
        vector<long long>suffix(n+1,0);
        // Now j denotes the smallest valid index
        j=n-1;
        for(int i=n-1;i>=0;i--){
            while(j>i&&positions[j]-positions[i]>=gap){
                j--;
            }
            // Store the index
            int next=j+1;
            // Then we have 2 options for this city
            long long skip=suffix[i+1];
            long long take=revenue[i]+suffix[next];
            // Take the maximum of these 2 choices
            suffix[i]=max(skip,take);
        }
        // Now we have the option to not build even a single digital billboard
        // So answer for this case will be:-
        long long ans=prefix[n];
        // Now we will consider each city as probable candidate for having a digital billboard
        // left and right denotes the last and the first cities which are '2*gap' apart in the left and right side of the digital billboard resp
        int left=0;
        int right=1;
        for(int i=0;i<n;i++){
            // Compute left:-
            while(left<i&&positions[i]-positions[left]>=2*gap){
                left++;
            }
            // Compute right:-
            while(right<=i||(right<n&&positions[right]-positions[i]<2*gap)){
                right++;
            }
            // Compute the total cost if we build a digital billboard in this city
            long long total=prefix[left]+(1LL*boost*revenue[i])+suffix[right];
            // Take the appropriate answer
            ans=max(ans,total);
        }
        // Return the final answer
        return ans;
    }
};
