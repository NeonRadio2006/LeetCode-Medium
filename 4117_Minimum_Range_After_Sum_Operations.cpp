// Either 0 or 1 operation is only required
// Why?
// First of all let's sort, so x<=y<=z
// If we don't perform any operation then answer is (z-x)
// Now if we perform one operation and replace x then elements will be (y,z,y+z) which will have z as the answer as maximum is (y+z) and minimum is y
// Now if we perform one operation and replace y then elements will be (x,z,x+z) which will have z as the answer as maximum is (x+z) and minimum is x
// Now if we perform one operation and replace z then elements will be (x,y,x+y) which will have y as the answer as maximum is (x+y) and minimum is x
// So the answer after performing 1 operation is y
// Now after trial error we discover that performing more operation leads in increasing the range more
class Solution {
public:
    int minRange(int a, int b, int c) {
        // Case 1:- All the 3 elements are equal
        // In this we will perform the operation 0 times as performing the operation will increase the range
        if(a==b&&b==c){
            return 0;
        }
        // Case 2:- All the 3 elements are distinct
        // WLOG, we assume that a<b<c
        // If we don't perform any operation then answer will be (c-a)
        // And if we perform a operation then minimum possible answer is b
        // So just return minimum between (c-a) and b
        if(a!=b&&b!=c&&a!=c){
            return min(max({a,b,c})-min({a,b,c}),a+b+c-(max({a,b,c})+min({a,b,c})));
        }
        // Case 3:- Any two of the elements are same
        // Now we have to determiin whether minimum element occurs twice or the maximum one
        int numberOfMin=(a==min({a,b,c}))+(b==min({a,b,c}))+(c==min({a,b,c}));
        int numberOfMax=(a==max({a,b,c}))+(b==max({a,b,c}))+(c==max({a,b,c}));
        // Case 3.1:- If minimum element occurs twice
        // WLOG, a=b<c
        // If we don't perform any operation then answer will be (c-a)
        // And if we perform a operation then minimum possible answer is the minimum element itself
        // So just return minimum between (c-a) and a
        if(numberOfMin==2){
            return min(min({a,b,c}),max({a,b,c})-min({a,b,c}));
        }
        // Case 3.2:- If maximum element occurs twice
        // WLOG, a<b=c
        // If we don't perform any operation then answer will be (c-a)
        // And if we perform a operation then minimum possible answer is the maximum element itself
        // So just return minimum between (c-a) and c
        return min(max({a,b,c}),max({a,b,c})-min({a,b,c}));
    }
};
