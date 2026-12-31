// Time:- O(1)
// Space:- O(1)
class Solution {
public:
    int countVowelStrings(int n) {
        // Lexicographically sorted means normal sorting
        // Let c1,c2,c3,c4 and c5 denote the number of a's, e's, i's, o's and u's resp such that c1+c2+c3+c4+c5=n where c1,c2,c3,c4,c5>=0
        // After picking occurence of each vowel there is only way to arrange them
        // We can use stars and bars technique for this
        // As there are n identical places (stars)
        // And (5-1) dividers
        // So total number of ways to choose c1,c2,c3,c4 and c5 for fixed n is ⁿ⁺⁵⁻¹C₅₋₁ = ⁿ⁺⁴C₄
        n+=4;
        return n*(n-1)*(n-2)*(n-3)/24;
    }
};
