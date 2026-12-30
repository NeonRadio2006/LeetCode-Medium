// Time:- O(1)
// Space:- O(1)
class Solution {
public:
    int minBishopMoves(vector<int>& source, vector<int>& target) {
        // Check if source and target are of same color or not
        int sourceMod=(source[0]+source[1])%2;
        int targetMod=(target[0]+target[1])%2;
        // If not then it is not possible
        if(sourceMod!=targetMod){
            return -1;
        }
        // Check if the source and target are in same or diagonal or not
        // If they are then it will take only move
        if(abs(source[0]-target[0])==abs(source[1]-target[1])){
            return 1;
        }
        // Otherwise minimum of 2 moves is enough
        return 2;
    }
};
