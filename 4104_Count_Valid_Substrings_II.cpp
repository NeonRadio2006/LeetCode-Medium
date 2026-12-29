// Time:- O(n)
// Space:- O(1)
class Solution {
public:
    long long countValidSubstrings(string s) {
        // 'lastA'   -> largest starting index of an 'a' seen so far (at or before r)
        // 'lastAB'  -> largest starting index of an "ab" subsequence ending at or before r
        // 'lastABC' -> largest starting index of an "abc" subsequence ending at or before r
        // Initialize all to -1 because no subsequence has been formed yet
        int lastA=-1,lastAB=-1,lastABC=-1;
        long long ans=0;
        // Treat 'r' as the right endpoint of all substrings ending at index 'r'
        for(int r=0;r<(int)s.size();r++){
            if(s[r]=='a'){
                // A new 'a' at index 'r' can start a fresh "ab" later,
                // so 'r' becomes the latest starting index for 'a'
                lastA=r;
            }
            else if(s[r]=='b'){
                // Pairing this 'b' with the latest 'a' (at 'lastA') forms an "ab" subsequence
                // that starts at 'lastA' and ends at 'r'.
                // Note: Use max(lastAB, lastA) so an earlier, further-right "ab" isn't overwritten
                // if a new 'b' appears without a new 'a' in between (though lastA is monotonic, max is safer)
                lastAB = lastA;
            }
            else{
                // s[r] == 'c'
                // Pairing this 'c' with the latest "ab" (which started at 'lastAB') completes
                // an "abc" subsequence starting at 'lastAB' and ending at 'r'.
                // Use max(lastABC, lastAB) so we never move the forbidden boundary backwards 
                lastABC=lastAB;
            }
            // Why does (r - lastABC) count all valid substrings ending at 'r'?
            // - Any substring s[l .. r] starting at l <= lastABC will enclose the "abc"
            //   subsequence that starts at 'lastABC' and ends at or before 'r' -> INVALID.
            // - Any substring s[l .. r] starting strictly after 'lastABC' (i.e., lastABC < l <= r)
            //   cannot contain any complete "abc" subsequence -> VALID.
            // - The valid starting indices are l = lastABC + 1, lastABC + 2, ..., r.
            // - Number of valid starting indices = r - (lastABC + 1) + 1 = r - lastABC.
            ans+=r-lastABC;
        }
        return ans;
    }
};
