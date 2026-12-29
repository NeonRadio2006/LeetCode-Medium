// Time:- O(n)
// Space:- O(1)
// The source can be transformed into targe if and only if the total sum of all the elements in source is equal to the total sum of all the elements in target. This is a necessary condition
// Why is this a necessary condition?
// Let S be the sum of all the elements in source before performing any operation
// Now after performing an operation on indices i and j both source[i] and source[j] changes to (source[i]+source[j]-delta) and delta resp
// So the new sum is S-(s[i]+s[j])+(source[i]+source[j]-delta)+delta, which is still equal to S
// Hence the total sum of the source array never changes on performing any number of operations
// Why is this condition also sufficient?
// As we do source[j]=delta and choice of delta is independent which means that we can change source[j] to any element we want
// So for every idx from 0 to (n-2) we take i=n-1 and j=idx with delta=source[idx]
// After performing this operation for every index from 0 to (n-2) we have all the first (n-1) elements equal to target
// Now as the usm total sum is same the last element has to be equal by own after performing all the operations
// Hence this is a sufficient condition
class Solution {
public:
    bool canTransform(vector<int>& source, vector<int>& target) {
        long long sourceSum=accumulate(source.begin(),source.end(),0LL);
        long long targetSum=accumulate(target.begin(),target.end(),0LL);
        return sourceSum==targetSum;
    }
};
