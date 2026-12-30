// Time:- O(nlog²x)
// Space:- O(26 + logx)
// AC
class Solution {
public:
    string find(int x,unordered_map<int,string>&power2Strings){
        // Base Case:- If x is 0 then return empty string
        if(x==0){
            return "";
        }
        // Initialize empty string as answer
        string ans="";
        // Find p such that 2ᴾ<=x
        int p=0;
        while((1<<p)<=x){
            p++;
        }
        p--;
        p=min(p,25);
        // Attach the answer for length 2ᴾ and call this function recursively for remaining length
        ans=power2Strings[p]+find(x-(1<<p),power2Strings);
        // Return the answer for this x
        return ans;
    }
    vector<string> largestString(vector<int>& nums) {
        // Initialize the size of nums
        int n=nums.size();
        // Here key is the p of 2ᴾ
        // And value is the lexicographically largest string for x = 2ᴾ
        // After dry run and observation the lexicographically largest string for x = 2ᴾ for some p>=0 is the pth character of english alphabet (0-based indexing)
        // So storing every such string
        unordered_map<int,string>power2Strings;
        for(int power=0;power<26;power++){
            char ch='a'+power;
            power2Strings[power]=string(1,ch);
        }
        // Initialize empty answer vector
        vector<string>ans;
        // Store answer for each x in nums
        for(int i=0;i<n;i++){
            ans.push_back(find(nums[i],power2Strings));
        }
        // Return the final answer
        return ans;
    }
};
