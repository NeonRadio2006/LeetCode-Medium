// 1.Pure Recursive Approach
// Time:- O(1001 x 4ᴾ) [P=presses]
// Space:- O(1001 x (P + min(8,4ᴾ))) [P=presses]
// TLE
class Solution {
public:
    void find(int pressesMade,int presses,bitset<1001>curr,bitset<1001>&button1,bitset<1001>&button2,bitset<1001>&button3,bitset<1001>&button4,unordered_set<bitset<1001>>&st){
        // Base Case:- If total of 'presses' button presses are made then insert curr into the set and return
        if(pressesMade==presses){
            st.insert(curr);
            return;
        }
        // Press button 1
        find(pressesMade+1,presses,curr^button1,button1,button2,button3,button4,st);
        // Press button 2
        find(pressesMade+1,presses,curr^button2,button1,button2,button3,button4,st);
        // Press button 3
        find(pressesMade+1,presses,curr^button3,button1,button2,button3,button4,st);
        // Press button 4
        find(pressesMade+1,presses,curr^button4,button1,button2,button3,button4,st);
    }
    int flipLights(int n, int presses) {
        // Generate a bitset mask for each button which represents the operation performed by each button
        bitset<1001>button1,button2,button3,button4;
        // Calculating the bitset mask for each button
        for(int i=1;i<=n;i++){
            // Set this bit in button1 as button 1 toggles every bit
            button1.set(i);
            // Set this bit in button2 iff it is a bit in an even index as button 2 toggles every even index bit
            if(i%2==0){
                button2.set(i);
            }
            // Set this bit in button3 iff it is a bit in an odd index as button 3 toggles every odd index bit
            if(i%2==1){
                button3.set(i);
            }
            // Set this bit in button4 iff it is on the index of the form 3k + 1 where k= 0,1,2,3,... 
            if((i-1)%3==0){
                button4.set(i);
            }
        }
        // Create an unordered set to store all the unique statuses
        unordered_set<bitset<1001>>st;
        // Initialize a dummy bitset
        bitset<1001>curr;
        // Set every bit from 1 to n denoting the initial configuration
        for(int i=1;i<=n;i++){
            curr.set(i);
        }
        // Call the recursive function
        find(0,presses,curr,button1,button2,button3,button4,st);
        // Return the size of the unordered set
        return st.size();
    }
};
// 2.Memoized Approach
// Time:- O(1001 x P + n) [P=presses]
// Space:- O(1001 x P) [P=presses]
// AC
class Solution {
public:
    void find(int pressesMade,int presses,bitset<1001>curr,bitset<1001>&button1,bitset<1001>&button2,bitset<1001>&button3,bitset<1001>&button4,vector<unordered_set<bitset<1001>>>&visited){
        // Base Case 1:- If this curr has already been computed for this recursion level then return
        if(visited[pressesMade].count(curr)){
            return;
        }
        // Insert this curr for this recusrion level
        visited[pressesMade].insert(curr);
        // Base Case 2:- If total of 'presses' button presses are made then insert curr into the set and return
        if(pressesMade==presses){
            return;
        }
        // Press button 1
        find(pressesMade+1,presses,curr^button1,button1,button2,button3,button4,visited);
        // Press button 2
        find(pressesMade+1,presses,curr^button2,button1,button2,button3,button4,visited);
        // Press button 3
        find(pressesMade+1,presses,curr^button3,button1,button2,button3,button4,visited);
        // Press button 4
        find(pressesMade+1,presses,curr^button4,button1,button2,button3,button4,visited);
    }
    int flipLights(int n, int presses) {
        // Generate a bitset mask for each button which represents the operation performed by each button
        bitset<1001>button1,button2,button3,button4;
        // Calculating the bitset mask for each button
        for(int i=1;i<=n;i++){
            // Set this bit in button1 as button 1 toggles every bit
            button1.set(i);
            // Set this bit in button2 iff it is a bit in an even index as button 2 toggles every even index bit
            if(i%2==0){
                button2.set(i);
            }
            // Set this bit in button3 iff it is a bit in an odd index as button 3 toggles every odd index bit
            if(i%2==1){
                button3.set(i);
            }
            // Set this bit in button4 iff it is on the index of the form 3k + 1 where k= 0,1,2,3,... 
            if((i-1)%3==0){
                button4.set(i);
            }
        }
        // Create an  vector of unordered set to store all the unique statuses for each recursion level
        // We reach same state multiple times, for ex:- for two presses presseing button1 and then button2 results same as pressing button2 and then button1
        vector<unordered_set<bitset<1001>>>visited(presses+1);
        // Initialize a dummy bitset
        bitset<1001>curr;
        // Set every bit from 1 to n denoting the initial configuration
        for(int i=1;i<=n;i++){
            curr.set(i);
        }
        // Call the recursive function
        find(0,presses,curr,button1,button2,button3,button4,visited);
        // Return the size of the unordered set at the 'presses' index
        return visited[presses].size();
    }
};
// 3.Better Approach
// Time:- O(1001 + n) 
// Space:- O(1001) 
// AC
class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<bitset<1001>>st;
        // Pressing a single button even times cancels out it's overall effect
        // Mask from 0...15 denotes the bulbs which are pressed odd number of times
        // If a bit is set in the mask that means that bulb is pressed odd number of times within the course of all the operations
        for(int mask=0;mask<16;mask++){
            int cnt= __builtin_popcount(mask);
            // For this to be possible the number of set bits in the mask should be lesser than the number of presses
            // Also if (presses-cnt) is not even that means there is another bulb which was pressed odd number of times
            if(cnt>presses||(presses-cnt)%2!=0){
                continue;
            }
            // Initialize a dummy bitset
            bitset<1001>curr;
            // For every bit in the bitset...
            for(int i=1;i<=n;i++){
                // The bulb was initially in ON configuration
                int on=1;
                // Flip acc to the mask
                if(mask&1)on^=1;
                if(mask&2)on^=(i%2== 0);
                if(mask&4)on^=(i%2==1);
                if(mask&8)on^=((i-1)%3==0);
                // If the buld still remains in ON configuration then set this bit in the bitset
                if(on){
                    curr.set(i);
                }
            }
            // Insert this status into the set
            st.insert(curr);
        }
        // Return the size of the set
        return st.size();
    }
};
// 4.Improved Approach
// Time:- O(1001) 
// Space:- O(1001) 
// AC
class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<bitset<1001>>st;
        // Pressing a single button even times cancels out it's overall effect
        // Mask from 0...15 denotes the bulbs which are pressed odd number of times
        // If a bit is set in the mask that means that bulb is pressed odd number of times within the course of all the operations
        for(int mask=0;mask<16;mask++){
            int cnt= __builtin_popcount(mask);
            // For this to be possible the number of set bits in the mask should be lesser than the number of presses
            // Also if (presses-cnt) is not even that means there is another bulb which was pressed odd number of times
            if(cnt>presses||(presses-cnt)%2!=0){
                continue;
            }
            // Initialize a dummy bitset
            bitset<1001>curr;
            // By analyzing we discover that the button 1 is useless as pressing both button 2 and 3 generates result of button 1
            // Now by observation we discover that only first 6 bulbs are necessary and pattern repeats for next 6 and then next 6 so on...
            // Every bulb at positions x and (x+6) behaves identically, on pressing any button either both of them gets toggled or both of remains un-toggled
            // For every bit in the bitset...
            for(int i=1;i<=min(n,6);i++){
                // The bulb was initially in ON configuration
                int on=1;
                // Flip acc to the mask
                if(mask&1)on^=1;
                if(mask&2)on^=(i%2== 0);
                if(mask&4)on^=(i%2==1);
                if(mask&8)on^=((i-1)%3==0);
                // If the buld still remains in ON configuration then set this bit in the bitset
                if(on){
                    curr.set(i);
                }
            }
            // Insert this status into the set
            st.insert(curr);
        }
        // Return the size of the set
        return st.size();
    }
};
// 5.Best Approach
// Time:- O(1) 
// Space:- O(1) 
// AC
class Solution {
public:
    int flipLights(int n, int presses) {
        // If presses are 0 then there is no option and all bulb remains turned ON
        // Hence only 1 possibility
        if(presses==0){
            return 1;
        }
        // If there is only 1 bulb then and presses>0 then there are only 2 possibilities which are the bulb being either in ON or OFF configuration
        // Hence returning 2
        if(n==1){
            return 2;
        }
        // If there are only 2 bulbs and only 1 press is allowed then the answer is 3
        // If we press button 1 then it results in 00
        // If we press button 2 then it results in 01
        // If we press button 3 then it results in 10
        // If we press button 4 then it results in 10
        // Hence only 3 possibilities
        if(n==2&&presses==1){
            return 3;
        }
        // If either the number of bulbs are 2 OR only 1 press is allowed then answer is 4
        // Case 1:- Number of bulbs are 2 and Number of presses is greater than 1
        // Then from 2 bulbs only  4 possible results are possible which are 00,10,01,11
        // Case 2:- Number of bulbs are greater than 2 but only 1 press is allowed
        // If we press button 1 then it results in 00...0
        // If we press button 2 then it results in 1010..
        // If we press button 3 then it results in 0101..
        // If we press button 4 then it results in 0110..
        // Hence only 4 possibilities in either of the two cases 
        if(n==2||presses==1){
            return 4;
        }
        // At this point n>=3 and presses>=2
        // Now let's analyze what happens on pressing 2 times
        // B1->B1:- This produces net effect of 0, resulting in 11...1
        // B1->B2:- This produces same effect as pressing B3 once, resulting in 010101...
        // B1->B3:- This produces same effect as pressing B2 once, resulting in 101010...
        // B1->B4:- This results in 100100100100... (the pattern 100100 repeats)
        // B2->B1:- Same as B1->B2
        // B2->B2:- This produces net effect of 0, resulting in 11...1
        // B2->B3:- This produces same effect as pressing B1 once, resulting in 00...0
        // B2->B4:- This results in 001110001110... (the pattern 001110 repeats)
        // B3->B1:- Same as B1->B3
        // B3->B2:- Same as B2->B3
        // B3->B3:- This produces net effect of 0, resulting in 11...1
        // B3->B4:- This results in 110001110001... (the pattern 110001 repeats)
        // B4->B1:- Same as B1->B4
        // B4->B2:- Same as B2->B4
        // B4->B3:- Same as B3->B4
        // B4->B4:- This produces net effect of 0, resulting in 11...1
        // Hence only 7 possibilities
        if(presses==2){
            return 7;
        }
        // Now n>=3 and presses>2
        // Remember that order does not matter so we can arrange in any order
        // Case 1:- If the number of presses are even
        // Case 1.1:- All buttons appear even number of times
        // As every button appears even number of times, every button cancels itself producing a net change of 0 which results in 11...1 (no new configuration)
        // Case 1.2:- Any one of the button appears odd number of times and the rest 3 appears even number of times
        // This case is not possible as the buttons appearing even number of times results in even number of presses and if one button appears odd number of times then total presses would not be even
        // Case 1.3:- Any two of the button appears odd number of times and the rest 2 appears even number of time
        // Buttons appearing even number of times cancels out each other
        // Let's say Bi and Bj appeared O1 and O2 times resp where O1 and O2 are odd numbers. WLOG, O1<=O2
        // Now let x=(Bi^Bj)^(Bi^Bj)^... O1 times and y=Bj^Bj^Bj... (O2-O1)times. Final ans is x^y now y is 0 as (O2-O1) is even as both O1 and O2 are odd and x=Bi^Bj
        // Now these configurations are also discovered (no new configuration)
        // Case 1.4:- Any 3 buttons appear odd number of times and the remaining one appear even number of times
        // This case is not possible as the buttons appearing odd number of times result in odd number of presses and if one button appears even number of times then total presses would not be even
        // Case 1.5:- All buttons appear odd number of times
        // Let's say buttons Bp,Bq,Br and Bs appeared O1,O2,O3 and O4 times resp where O1,O2,O3 and O4 are odd numbers. WLOG O1<=O2 and O3<=O4 
        // By using the understanding of Case 1.3 we can say that x1=Bp^Bq and x2=Br^Bs and final ans is x1^x2 which is Bp^Bq^Br^Bs
        // Now as we can see that every button is present in the final ans which means there exists B1^B2^B3 in the final answer which gives net change of 0 as B1=B2^B3
        // Which at then produces the same effect as pressing B4 once, resulting in 011011011011... (new configuration)
        // Case 2:- If the number of presses are odd
        // Now separate 1 press and rest (presses-1) presses 
        // Now as presses is odd then (presses-1) is even which only give one new configuration as discussed above
        // Case 2.1:- The result of (presses-1) results in the answer of Case 1.5
        // Now there are 4 options for that 1 separate press and Case 1.5 gives change of B4 so the final ans is Bi^B4 which gives no new configuration (no new configuration)
        // Case 2.2:- The result of (presses-1) results in the answer of Case 1.1
        // Now there are 4 options for that 1 separate press and Case 1.1 gives change of 0 so the final answer is Bi which gives no new configuration (no new configuration)
        // Case 2.3:- The result of (presses-1) results in the answer of Case 1.3
        // Now there are 4 options for that 1 separate press and Case 1.3 gives change of Bi^Bj so the final answer is Bk^Bi^Bj
        // Case 2.3.1:- At least two of the buttons among Bi,Bj and Bk are same
        // The two same buttons cancels out each other which gives change of pressing any one of the 4 buttons once which at the end gives no new configuration (no new configuration)
        // Case 2.3.2:- All the three buttons are different
        // Now there are only 4 possible combinations which are (B1^B2^B3),(B1^B2^B4),(B1^B3^B4) and (B2^B3^B4)
        // Which all results in net change of 0,B3^B4,B2^B4 and B1^B4 by substituting B1=B2^B3 or vice-versa which at the end gives no new configuration (no new configuration)
        // Hence for presses>2 we can reach all the 7 status (discussed in presses==2) with one new configuration (discussed in Case 1.5) giving us total of 7+1 statuses
        return 8;
    }
};
