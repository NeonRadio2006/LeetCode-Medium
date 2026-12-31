// Time:- O(1)
// Space:- O(1)
class Solution {
public:
    long long maximumValue(int n, int s, int m) {
        // If n is 1 then maximum element is s itself
        if(n==1){
            return (long long)s;
        }
        // By trial and error we discover that
        // s < s+m > s+m-1 < s+2m-1 > s+2m-2 < s+3m-2 > ...
        // s > s-1 < s+m-1 > s+m-2 < s+2m-2 > ...
        // These are the two optimal arrangements
        // If n is even the first sequence always produces a greater answer than the second sequence
        // If n is odd and if we make it using the second sequence the last element is always 1 less than the actual answer so adding 1
        // General term of both sequence can be made using n,s and m
        long long h=(long long)n/2;
        if(n%2){
            return (long long)(s+h*m-h+1);
        }
        return (long long)(s+h*m-(h-1));
    }
};
