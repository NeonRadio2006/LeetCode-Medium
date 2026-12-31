// Time:- O(n²)
// Space:- O(1)
// AC
class Solution {
public:
    int minOperations(string s) {
        // Initialize the length of the string
        int n=s.length();
        // Initialize answer with infinity
        int ans=INT_MAX;
        // Try rotating (n-1) times
        for(int i=0;i<n;i++){
            // Cost after left rotating i times
            int cost=i;
            // Match the characters
            for(int j=0;j<n/2;j++){
                char a=s[(i+j)%n];
                char b=s[(n-1-j+i)%n];
                // Determine the difference between two characters
                int diff=abs(a-b);
                // Either the diff OR (26-diff) is the answer
                // Take the minimum of the two and it to the answer
                cost+=min(diff,26-diff);
            }
            // Update the answer accordingly
            ans=min(ans,cost);
        }
        // Return the final answer
        return ans;
    }
};
