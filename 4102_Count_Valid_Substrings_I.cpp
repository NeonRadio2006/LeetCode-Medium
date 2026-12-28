// 1.First Approach
// Time:- O(n)
// Space:- O(X) [ X=number of occurences of "abc" in s]
// AC
class Solution {
public:
    long long countValidSubstrings(string s) {
        // Determine the length of the input string
        int n=s.length();
        // Initialize the answer with 0
        long long ans=0;
        // This stores the indices of s where "abc" occurs, particulary it will store the indices of the character 'a' of "abc" for every occurence of "abc"
        vector<int>indicesOfabc;
        // Traversing the string s
        int i=0;
        while(i<n-2){
            // If we have encounterd an occurence of "abc"
            if(s[i]=='a'&&s[i+1]=='b'&&s[i+2]=='c'){
                // Then push this i for future
                indicesOfabc.push_back(i);
                // Increment i by 3 to reduce redundant checks
                i+=3;
            }
            // Increment i by 1 if any occurence of "abc" is still not found
            else{
                i++;
            }
        }
        // If there are no occurence of "abc" in s then every substring is valid
        if(indicesOfabc.empty()){
            return 1LL*n*(n+1)/2;
        }
        // Now let's analyze how to calculate number of substrings
        // Let ...{p}...abc...{q}...abc...{r}... be s
        // Here q is the number of characters between two abc's
        // p and r are the number of characters before the first and after the last occurence of abc
        // Our current target:- Valid number of substrings in the part bc...{q}...ab of s excluding the substrings "b", "c", "b" and "c"(We will add these afterwards)
        // So there are total of (q+4) characters. So total number of substrings are (q+4)(q+5)/2 but we also have to subtract 4
        // Making final ans as (q² + 9q + 12)/2 for this part
        // Now for the parts before and after the first and last occurence
        // We can apply the same formula by using p and r insted of q
        // But notice that we have over calculated for these part
        // Now how to determine how much to subatract?
        // Consider a imaginary bc before the 'p' characters making it bc...{p}...ab
        // Now we have to subtract all the substrings starting from b and c and also are of length greater than 1
        // Number of substrings starting from b will be (p+3) as there are (p+3) distinct end points
        // Number of substrings starting from c will be (p+2) as there are (p+2) distincr end points
        // Hence total of (2p + 5)
        // Same applies for r
        // Now notice that we still have not calculated the length 1 substrings of any of the occurence of "abc"
        // As every occurence of "abc" produces 3 of them which are "a", "b"  and "c"
        // So add 3*(number of occurence of "abc")
        int startIdx=0;
        for(int j=0;j<indicesOfabc.size();j++){
            int idx=indicesOfabc[j];
            int len=idx-startIdx;
            long long combinations=(long long)((len*len+9*len+12)/2);
            if(j==0){
                ans+=(combinations-(2*len+5));
            }
            else{
                ans+=(combinations);
            }
            startIdx=idx+3;
        }
        int len=n-startIdx;
        long long combinations=(long long)((len*len+9*len+12)/2);
        ans+=(combinations-(2*len+5));
        ans+=(3LL*indicesOfabc.size());
        return ans;
    }
};
// 2.Second Approach
// Time:- O(n)
// Space:- O(1) 
// AC
class Solution {
public:
    long long countValidSubstrings(string s) {
        // Initialize the answer with 0
        long long ans=0;
        // 'left' marks the earliest valid starting index for any substring ending at 'right'
        // Initially 0, because before seeing any "abc", a substring can start from the very beginning
        int left=0;
        // Traverse the string treating 'right' as the ending index of our substrings
        for(int right=0;right<(int)s.length();right++){
            // Check if the current index 'right' completes an occurrence of "abc"
            // i.e., s[right-2 .. right] == "abc"
            if(right>=2&&s[right-2]=='a'&&s[right-1]=='b'&&s[right]=='c'){
                // Any substring ending at 'right' (or beyond) CANNOT start at or before 'a' (right - 2),
                // otherwise it would completely enclose this "abc"
                // The earliest safe starting position is now 'b' (right - 1)
                left=right-1; 
            }
            // Now, every starting index 'i' from 'left' to 'right' forms a valid substring s[i .. right]
            // Why? Because 'left' is always placed strictly after the 'a' of the most recent "abc",
            // so no substring starting at or after 'left' can contain any "abc"
            // Total valid substrings ending at 'right' = (right - left + 1)
            ans+=right-left+1;
        }
        return ans;
    }
};
