// 1.Brute Force Approach
// Time:- O(n²)
// Space:- O(n)
// TLE 
class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        // Initialize the number of robots
        int n=position.size();
        // rightmostRobo denotes the position of the right most robot of the group the current robot belongs to
        vector<int>rightmostRobo;
        // Make every robot as a separate group initially
        for(int i=0;i<n;i++){
            rightmostRobo.push_back(i);
        }
        bool merged=true;
        // Phase 1: Complete ALL t=0 merges (distance check) first
        while(merged){
            merged=false;
            // Check for every two adjacent groups
            for(int i=0;i<rightmostRobo.size()-1;i++){
                // Detemine the positions of the right most robots of the two group
                int left=rightmostRobo[i];
                int right=rightmostRobo[i+1];
                // Determine whether they are close enough to get merged
                bool close=(position[left+1]-position[left]<=distance);
                // If any of the above two consitions are true then the two groups will be merged at some point of time
                if(close){
                    // Erase the left group(s)
                    rightmostRobo.erase(rightmostRobo.begin()+i);
                    // Mark merged true for next iteration
                    merged=true;
                    break;
                }
            }
        }
        // Phase 2: Now run all t > 0 merges (speed check) on the surviving groups
        merged=true;
        while(merged){
            merged=false;
            // Check for every two adjacent groups
            for(int i=0;i<rightmostRobo.size()-1;i++){
                // Detemine the positions of the right most robots of the two group
                int left=rightmostRobo[i];
                int right=rightmostRobo[i+1];
                // Determine whether they are close enough to get merged
                bool close=(position[left+1]-position[left]<=distance);
                // Determine whether the left group is faster or otherwise it can never catch
                bool faster=(speed[left]>speed[right]);
                // If any of the above two consitions are true then the two groups will be merged at some point of time
                if(close||faster){
                    // Erase the left group(s)
                    rightmostRobo.erase(rightmostRobo.begin()+i);
                    // Mark merged true for next iteration
                    merged=true;
                    break;
                }
            }
        }
        // Return the final answer 
        return rightmostRobo.size();
    }
};
// 2.Better Approach
// Time:- O(nlogn)
// Space:- O(n)
// AC
class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        // Initialize the number of robots
        int n=position.size();
        // max-heap holds speeds of surviving group
        priority_queue<int>pq;
        for(int i=0;i<n;i++){
            // Ignore the robot which gets merged at t=0
            // This is the phase 1 from the brute force approach
            if(i<n-1&&position[i+1]-position[i]<=distance){
                continue;
            }
            // If the current top group in the priority queue is faster than our current robot then pop which mans that it got merged
            // This is the phase 2 from the brute force approach
            while(!pq.empty()&&pq.top()>speed[i]){
                pq.pop();
            }
            // Push the speed of the new surviving group
            pq.push(speed[i]);
        }
        // Return the final answer
        return pq.size();
    }
};
// 3.Optmized Approach
// Time:- O(n)
// Space:- O(n)
// AC
class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        // Initialize the number of robots
        int n=position.size();
        // Monotonic stack holds speeds of surviving group
        vector<int>st;
        for(int i=0;i<n;i++){
            // Ignore the robot which gets merged at t=0
            // This is the phase 1 from the brute force approach
            if(i<n-1&&position[i+1]-position[i]<=distance){
                continue;
            }
            // If the current top group in the stack is faster than our current robot then pop which mans that it got merged
            // This is the phase 2 from the brute force approach
            while(!st.empty()&&st.back()>speed[i]){
                st.pop_back();
            }
            // Push the speed of the new surviving group
            st.push_back(speed[i]);
        }
        // Return the final answer
        return st.size();
    }
};
// 4.Best Approach
// Time:- O(n)
// Space:- O(1)
// AC
class Solution {
public:
    int countGroups(vector<int>& position, vector<int>& speed, int distance) {
        // Initialize the number of robots
        int n=position.size();
        // Rightmost robot leads the final group
        int groups=1;         
        // Slowest leader seen so far on the right     
        int minSpeed=speed[n-1]; 
        for(int i=n-2;i>=0;i--){
            // Skip robot i if it merges into robot i + 1 at t = 0
            if (position[i+1]-position[i]<=distance){
                continue;
            }
            // Survives iff no leader to its right is strictly slower
            if(speed[i]<=minSpeed){
                groups++;
                minSpeed=speed[i];
            }
        }
        return groups;
    }
};
