// Time:- O(n)
// Space:- O(1)
class Solution {
public:
    string decryptMessage(string s) {
        // Determine the length of the string
        int n=s.length();
        // Initialize an empty answer string
        string ans="";
        // Index to traverse in s
        int i=0;
        int tokenIdx=0;
        while(i<n){
            // If this is the start of new token then store this starting idex
            if(!ans.empty()&&ans.back()==' '){
                tokenIdx=ans.length();
            }
            // If i is currently traversing through the encrypted message then insert it directly into the answer for now
            if(s[i]>='a'&&s[i]<='z'){
                ans.push_back(s[i]);
            }
            else if(s[i]>='0'&&s[i]<='9'){
                // startIdx denotes the index from where the keyu has started
                int startIdx=i;
                // Determine the key
                while(i<n&&s[i]>='0'&&s[i]<='9'){
                    i++;
                }
                int key=stoi(s.substr(startIdx,i-startIdx));
                // Shift only the required characters backwards
                for(int j=tokenIdx;j<ans.length();j++){
                    ans[j]='a'+((ans[j]-'a')-(key%26)+26)%26;
                }
                // Push a space character for next token
                ans.push_back(' ');
            }
            // Increment i
            i++;
        }
        // Pop the last space
        ans.pop_back();
        // Return the answer
        return ans; 
    }
};
