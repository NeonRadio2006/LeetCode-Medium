// 1.Brute Force
// Time:- O(n+m)
// Space:- O(m+26)
// AC
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        // Initialize the length of both the input string
        int n=s.length();
        int m=t.length();
        // Greedy Idea:- For every index i in s we assign the smallest available index j in t such that s[i]==s[j] which will minimize the difference between i and j
        // Usig deque so we can use pop_front
        vector<deque<int>>smallestIndexOf(26);
        for(int i=0;i<m;i++){
            int idx=t[i]-'a';
            smallestIndexOf[idx].push_back(i);
        }
        // Initialize the answer with 0
        long long ans=0;
        // Traverse in the string s
        for(int i=0;i<n;i++){
            int idx=s[i]-'a';
            // Add the difference to the answer
            ans+=(abs(i-smallestIndexOf[idx].front()));
            // Pop from front for next occurence of s[i]
            smallestIndexOf[idx].pop_front();
        }
        // Return the final answer
        return ans;
    }
};
// 2.Better  
// Time:- O(n)
// Space:- O(26)
// AC
class Solution {
public:
    long long findPermutationDifference(string s, string t) {
        // Initialize the length of both the input string
        int n=s.length();
        int m=t.length();
        // Count of character c in processed part of s minus its count in processed part of t
        int bal[26] = {0};
        // Sum of absolute balances of all characters
        int crossing = 0;
        long long ans=0;
        // Traverse in the string s
        // We imagine a boundary between every two adjacent indices
        // And the answer for this boundary is the number of pairs that crosses this boundary to pair up with some other character in the other string
        for(int i=0;i<n;i++){
            int idx1=s[i]-'a';
            int idx2=t[i]-'a';
            if(idx1!=idx2){
                // Add contribution of character in s
                crossing -= abs(bal[idx1]);
                bal[idx1]++;
                crossing += abs(bal[idx1]);
                // Subtract contribution of character in t
                crossing -= abs(bal[idx2]);
                bal[idx2]--;
                crossing += abs(bal[idx2]);
            }
            // Add to the answer
            ans+=crossing;
        }
        // Return the final answer
        return ans;
    }
};
