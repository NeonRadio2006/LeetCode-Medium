// 1.Simulating
// Time:- O(n²)
// Space:- O(n)
// TLE
class Solution {
public:
    // Merge function to merge same adjacent ranges
    queue<pair<int,pair<int,int>>>merge(queue<pair<int,pair<int,int>>>&nextState){
        queue<pair<int,pair<int,int>>>mergedState;
        while(!nextState.empty()){
            auto curr=nextState.front();
            nextState.pop();
            if(!mergedState.empty()&&mergedState.back().second==curr.second){
                mergedState.back().first+=curr.first;
            }
            else{
                mergedState.push(curr);
            }
        }
        return mergedState;
    }
    bool canRemoveAll(vector<int>& types, vector<int>& colors, vector<int>& groupSize) {
        // Initialzie the size
        int n=types.size();
        // currState stores {len,{type,color}} for continous subarray where both type an color are same
        queue<pair<int,pair<int,int>>>currState;
        // We remove every possible subarrya and store the remaining elements of the array after removal in different queue for next iteration
        queue<pair<int,pair<int,int>>>nextState;
        // Compute initial stae of the array
        int i=0;
        while(i<n){
            int len=0;
            while(i<n-1&&types[i]==types[i+1]&&colors[i]==colors[i+1]){
                len++;
                i++;
            }
            len++;
            currState.push({len,{types[i],colors[i]}});
            i++;
        }
        // Simulate:- 
        while(true){
            // Determine the size of our current state
            int size=currState.size();
            while(!currState.empty()){
                // Get the first continous range
                int len=currState.front().first;
                int type=currState.front().second.first;
                int color=currState.front().second.second;
                currState.pop();
                // And check if it can be removed completely then continue
                if((len%groupSize[type])==0){
                    continue;
                }
                // And if it is only possible to remove partially then remove as much as we can
                // Svae the remaining for future for next iteration as there are chances it can merge some other same group
                nextState.push({len%groupSize[type],{type,color}});
            }
            // If nothin got removed then no more operations are possible
            if(size==nextState.size()){
                break;
            }
            // Merge ranges in the next state as much as possible so that it can be used in an operation
            nextState=merge(nextState);
            // Assign the next state as new currState
            currState=move(nextState);
        }
        // If next state is not empty then there are elements which can't be removed
        // Hence return false
        if(!nextState.empty()){
            return false;
        }
        // Otherwise return true
        return true;
    }
};
// 2.Optimized
// Time:- O(n)
// Space:- O(n)
// AC
class Solution {
public:
    bool canRemoveAll(vector<int>& types, vector<int>& colors, vector<int>& groupSize) {
        // Initialzie the size
        int n=types.size();
        // Stack stores {len, {type, color}}
        vector<pair<int,pair<int,int>>>st;
        for(int i=0;i<n;i++){
            int t=types[i];
            int c=colors[i];
            // 1. Merge with top of stack if both type and color match
            if(!st.empty()&&st.back().second.first==t&&st.back().second.second==c){
                st.back().first++;
            }
            else{
                st.push_back({1,{t, c}});
            }
            // 2. Immediately remove completed groups of size groupSize[t]
            if(st.back().first==groupSize[t]){
                st.pop_back();
            }
        }
        // If all blocks collapsed cleanly, the stack will be empty
        return st.empty();
    }
};
