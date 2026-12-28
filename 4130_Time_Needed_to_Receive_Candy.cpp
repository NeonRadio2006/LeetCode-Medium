class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        // Initialize the answer with 0
        int ans=0;
        // Case 1:- If number of children before bob gets exhausted before the number of adults
        // Then we simply return the number of rounds that were required for all the children before bob
        if(min(numAdults/4,numChildren/8)==numChildren/8){
            ans=5*(numChildren/8);
        }
        // Case 2:- 
        else{
            // Exhaust all the adults
            ans+=(5*(numAdults/4));
            // Determine the remaining number of adults and the remaining number of children left before bob
            int x=numAdults;
            numAdults-=(4*(x/4));
            numChildren-=(8*(x/4));
            // If spillover choclates and the fixed 8 chocolates does not fulfill bob
            if(12-numAdults<=numChildren){
                // Distibute the 8+spillover
                numChildren-=(12-numAdults);
                // Add the round
                ans+=5;
                // Now children queue will get 12 per round
                ans+=(5*(numChildren/12));
            }
        }
        // Return the final answer
        return ans;
    }
};
