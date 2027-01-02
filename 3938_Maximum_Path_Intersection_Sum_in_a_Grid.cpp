// 1.Recursive
// Time:- O((ᵐ⁺ⁿ⁻²Cₘ₋₁)² x mn)
// Space:- O(mn + m + n)
// TLE
class Solution {
public:
    int find(int r1,int c1,int r2,int c2,int m,int n,vector<vector<int>>&freq,vector<vector<int>>&grid){
        // Base Case:- When both the players reach their resp destination then return the sum of elements at the cells which are visited 2 times
        if(r1==m-1&&c1==n-1&&r2==0&&c2==n-1){
            int sum=0;
            for(int i=0;i<m;i++){
                for(int j=0;j<n;j++){
                    // If freq is 2 then consider this element
                    if(freq[i][j]==2){
                        sum+=grid[i][j];
                    }
                }
            }
            return sum;
        }
        // Answer for this state
        int ans=INT_MIN;
        // First make player 1 reach it's destination and then we will move player 2
        if(r1<m-1||c1<n-1){
            // If player 1 can move down
            if(r1<m-1){
                // Increment the frequency of the cell just below this cell
                freq[r1+1][c1]++;
                // Find the answer
                ans=max(ans,find(r1+1,c1,r2,c2,m,n,freq,grid));
                // Backtrack
                freq[r1+1][c1]--;
            }
            if(c1<n-1){
                // Increment the frequency of the cell just right to this cell
                freq[r1][c1+1]++;
                // Find the answer
                ans=max(ans,find(r1,c1+1,r2,c2,m,n,freq,grid));
                // Backtrack
                freq[r1][c1+1]--;
            }
        }
        else{
            if(r2>=1){
                // Increment the frequency of the cell just above to this cell
                freq[r2-1][c2]++;
                // Find the answer
                ans=max(ans,find(r1,c1,r2-1,c2,m,n,freq,grid));
                // Backtrack
                freq[r2-1][c2]--;
            }
            if(c2<n-1){
                // Increment the frequency of the cell just right to this cell
                freq[r2][c2+1]++;
                // Find the answer
                ans=max(ans,find(r1,c1,r2,c2+1,m,n,freq,grid));
                // Backtrack
                freq[r2][c2+1]--;
            }
        }
        return ans;
    }
    int maxScore(vector<vector<int>>& grid) {
        // m denoted number of rows
        int m=grid.size();
        // n denotes number of columns
        int n=grid[0].size();
        // freq 2D vector to determine how mnay times a cell has been visited
        vector<vector<int>>freq(m,vector<int>(n,0));
        // Increment the initial cells of the player 1 and player 2
        freq[0][0]++;
        freq[m-1][0]++;
        // Call the function
        return find(0,0,m-1,0,m,n,freq,grid);
    }
};
// 2.Recursive 2.0
// Time:- O((ᵐ⁺ⁿ⁻²Cₘ₋₁)²)
// Space:- O(mn + n)
// TLE
class Solution {
public:
    // Imagine the grid as vertical strips of columns
    // Now no player can move towards left so once a player leaves column c they can never return back to the same column
    // Now suppose both players stepped into column c
    // Player stepped at row r1 and player 2 stepped at row r2
    // Now player 1 moves downwards till row nr1, so the covered columns by player 1 are [r1,nr1]
    // Now player 2 moves upwards till row nr2, so the covered columns by player 2 are [nr2,r2]
    // Now the elements in the overlapping range of these two ranges are shared by both players
    // To find sum of elements in the overlapping range in O(1) we will precompute prefix sum of each column
    // When ew move to next column player 1 enters from nr1 and player 2 enters from nr2
    // Now at the last column the shared range will be [r1,r2]
    int find(int c,int r1,int r2,int m,int n,vector<vector<int>>&pref){
        if(c==n-1){
            if(r1>r2){
                return 0;
            }
            return pref[r2][c]-(r1>0?pref[r1-1][c]:0);
        }
        int ans=INT_MIN;
        for(int nr1=r1;nr1<m;nr1++){
            for(int nr2=r2;nr2>=0;nr2--){
                int low=max(r1,nr2);
                int high=min(nr1,r2);
                int sharedSum=0;
                if(low<=high){
                    sharedSum=pref[high][c]-(low>0?pref[low-1][c]:0);
                }
                ans=max(ans,sharedSum+find(c+1,nr1,nr2,m,n,pref));
            }
        }
        return ans;
    }
    int maxScore(vector<vector<int>>& grid) {
        // m denoted number of rows
        int m=grid.size();
        // n denotes number of columns
        int n=grid[0].size();
        // pref[r][c] stores sum of elements from row 0 to r of column c
        vector<vector<int>>pref(m,vector<int>(n,0));
        for(int c=0;c<n;c++){
            pref[0][c]=grid[0][c];
            for(int r=1;r<m;r++){
                pref[r][c]=pref[r-1][c]+grid[r][c];
            }
        }
        // Call the function
        return find(0,0,m-1,m,n,pref);
    }
};
// 3.Memoized
// Time:- O(nm⁴)
// Space:- O(nm² + n)
// TLE
class Solution {
public:
    // Imagine the grid as vertical strips of columns
    // Now no player can move towards left so once a player leaves column c they can never return back to the same column
    // Now suppose both players stepped into column c
    // Player stepped at row r1 and player 2 stepped at row r2
    // Now player 1 moves downwards till row nr1, so the covered columns by player 1 are [r1,nr1]
    // Now player 2 moves upwards till row nr2, so the covered columns by player 2 are [nr2,r2]
    // Now the elements in the overlapping range of these two ranges are shared by both players
    // To find sum of elements in the overlapping range in O(1) we will precompute prefix sum of each column
    // When ew move to next column player 1 enters from nr1 and player 2 enters from nr2
    // Now at the last column the shared range will be [r1,r2]
    int find(int c,int r1,int r2,int m,int n,vector<vector<int>>&pref,vector<vector<vector<int>>>&dp){
        if(c==n-1){
            if(r1>r2){
                return 0;
            }
            return pref[r2][c]-(r1>0?pref[r1-1][c]:0);
        }
        // If this state has already been calculated then return immediately
        if(dp[c][r1][r2]!=INT_MIN){
            return dp[c][r1][r2];
        }
        int ans=INT_MIN;
        for(int nr1=r1;nr1<m;nr1++){
            for(int nr2=r2;nr2>=0;nr2--){
                int low=max(r1,nr2);
                int high=min(nr1,r2);
                int sharedSum=0;
                if(low<=high){
                    sharedSum=pref[high][c]-(low>0?pref[low-1][c]:0);
                }
                ans=max(ans,sharedSum+find(c+1,nr1,nr2,m,n,pref,dp));
            }
        }
        // Return and store the answer
        return dp[c][r1][r2]=ans;
    }
    int maxScore(vector<vector<int>>& grid) {
        // m denoted number of rows
        int m=grid.size();
        // n denotes number of columns
        int n=grid[0].size();
        // pref[r][c] stores sum of elements from row 0 to r of column c
        vector<vector<int>>pref(m,vector<int>(n,0));
        for(int c=0;c<n;c++){
            pref[0][c]=grid[0][c];
            for(int r=1;r<m;r++){
                pref[r][c]=pref[r-1][c]+grid[r][c];
            }
        }
        vector<vector<vector<int>>>dp(n,vector<vector<int>>(m,vector<int>(m,INT_MIN)));
        // Call the function
        return find(0,0,m-1,m,n,pref,dp);
    }
};
// 4.Improved Memoized
// Time:- O(nm²)
// Space:- O(nm² + n + m)
// TLE
class Solution {
public:
    // Imagine the grid as vertical strips of columns
    // Now no player can move towards left so once a player leaves column c they can never return back to the same column
    // Now suppose both players stepped into column c
    // Player stepped at row r1 and player 2 stepped at row r2
    // Now player 1 moves downwards till row nr1, so the covered columns by player 1 are [r1,nr1]
    // Now player 2 moves upwards till row nr2, so the covered columns by player 2 are [nr2,r2]
    // Now the elements in the overlapping range of these two ranges are shared by both players
    // To find sum of elements in the overlapping range in O(1) we will precompute prefix sum of each column
    // When ew move to next column player 1 enters from nr1 and player 2 enters from nr2
    // Now at the last column the shared range will be [r1,r2]
    int find(int c,int r1,int r2,int moved,int m,int n,vector<vector<int>>&pref,vector<vector<vector<vector<int>>>>&dp){
        if(c==n-1){
            if(r1>r2){
                return 0;
            }
            return pref[r2][c]-(r1>0?pref[r1-1][c]:0);
        }
        // If this state has already been calculated then return immediately
        if(dp[c][r1][r2][moved]!=INT_MIN){
            return dp[c][r1][r2][moved];
        }
        // moved == 0: We just stepped into column c. r1 and r2 are the real entry rows
        // moved == 1: We already used r1 + 1 or r2 - 1 to shrink the interval inside column c
        // We can remove the double nested loops 
        // Once r1 > r2, they can never share a cell again.
        // There are 4 choices:-
        // Choice 1: Both step right into column c + 1
        // (They only share a cell right now if r1 == r2)
        int curCell=(r1==r2)?(pref[r1][c]-(r1>0?pref[r1-1][c]:0)):0;
        int ans=curCell+find(c+1,r1,r2,0,m,n,pref,dp);
        // Choice 2: Cross in column c -> take overlap [r1, r2], future columns give 0
        // (only valid if m > 1, because on a 1-row grid they can never cross)
        if (r1 < r2) {
            // Length >= 2 overlap is always valid
            ans=max(ans,pref[r2][c]-(r1>0?pref[r1-1][c]:0));
            // Single boundary-cell crossings only valid at true entry rows
            if(moved==0){
                if(r1>0){
                    ans=max(ans,curCell);
                } 
                if(r2<m-1){
                    ans=max(ans,pref[r2][c]-(r2>0?pref[r2-1][c]:0));
                }
            }
        }
        else if(moved==0&&m>1){
            // r1 == r2: single-cell crossing only valid if they truly entered together
            ans=max(ans,curCell);
        }
        // Choice 3 & 4: Shrink [r1, r2] one step at a time instead of using nested loops
        if (r1<r2){
            // P1 moves down 1
            ans=max(ans,find(c,r1+1,r2,1,m,n,pref,dp));
            // P2 moves up 1 
            ans=max(ans,find(c,r1,r2-1,1,m,n,pref,dp)); 
        }
        // Return and store the answer
        return dp[c][r1][r2][moved]=ans;
    }
    int maxScore(vector<vector<int>>& grid) {
        // m denoted number of rows
        int m=grid.size();
        // n denotes number of columns
        int n=grid[0].size();
        // pref[r][c] stores sum of elements from row 0 to r of column c
        vector<vector<int>>pref(m,vector<int>(n,0));
        for(int c=0;c<n;c++){
            pref[0][c]=grid[0][c];
            for(int r=1;r<m;r++){
                pref[r][c]=pref[r-1][c]+grid[r][c];
            }
        }
        vector<vector<vector<vector<int>>>>dp(n,vector<vector<vector<int>>>(m,vector<vector<int>>(m,vector<int>(2,INT_MIN))));
        // Call the function
        return find(0,0,m-1,0,m,n,pref,dp);
    }
};
// 5.Tabulation
// Time:- O(nm²)
// Space:- O(nm²)
// TLE
class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> pref(m, vector<int>(n, 0));
        for (int c = 0; c < n; c++) {
            pref[0][c] = grid[0][c];
            for (int r = 1; r < m; r++) {
                pref[r][c] = pref[r - 1][c] + grid[r][c];
            }
        }

        vector<vector<vector<vector<int>>>> dp(
            n, vector<vector<vector<int>>>(m, vector<vector<int>>(m, vector<int>(2, INT_MIN)))
        );

        // Base case: last column (c = n - 1)
        for (int r1 = 0; r1 < m; r1++) {
            for (int r2 = r1; r2 < m; r2++) {
                int rangeSum = pref[r2][n - 1] - (r1 > 0 ? pref[r1 - 1][n - 1] : 0);
                dp[n - 1][r1][r2][0] = rangeSum;
                dp[n - 1][r1][r2][1] = rangeSum;
            }
        }

        // Fill columns from right to left
        for (int c = n - 2; c >= 0; c--) {
            for (int r1 = m - 1; r1 >= 0; r1--) {
                for (int r2 = r1; r2 < m; r2++) {
                    int curCell = grid[r1][c];
                    int rangeSum = pref[r2][c] - (r1 > 0 ? pref[r1 - 1][c] : 0);

                    for (int moved = 1; moved >= 0; moved--) {
                        // Choice 1: Both step right into column c + 1
                        int ans = (r1 == r2 ? curCell : 0) + dp[c + 1][r1][r2][0];

                        // Choice 2: Cross in column c and stop
                        if (r1 < r2) {
                            ans = max(ans, rangeSum);
                            if (moved == 0) {
                                if (r1 > 0) ans = max(ans, curCell);
                                if (r2 < m - 1) ans = max(ans, grid[r2][c]);
                            }
                        } else if (moved == 0 && m > 1) {
                            ans = max(ans, curCell);
                        }

                        // Choice 3 & 4: Shrink [r1, r2] inside column c
                        if (r1 < r2) {
                            ans = max(ans, dp[c][r1 + 1][r2][1]);
                            ans = max(ans, dp[c][r1][r2 - 1][1]);
                        }

                        dp[c][r1][r2][moved] = ans;
                    }
                }
            }
        }

        return dp[0][0][m - 1][0];
    }
};
// 6.Space-Optimized 
// Time:- O(nm²)
// Space:- O(m²)
// TLE
class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> pref(m, 0);
        vector<vector<int>> next(m, vector<int>(m, 0));

        // Base case: last column (c = n - 1)
        pref[0] = grid[0][n - 1];
        for (int r = 1; r < m; r++) {
            pref[r] = pref[r - 1] + grid[r][n - 1];
        }
        for (int r1 = 0; r1 < m; r1++) {
            for (int r2 = r1; r2 < m; r2++) {
                next[r1][r2] = pref[r2] - (r1 > 0 ? pref[r1 - 1] : 0);
            }
        }

        // Fill columns from right to left
        for (int c = n - 2; c >= 0; c--) {
            // 1D prefix sum for column c
            pref[0] = grid[0][c];
            for (int r = 1; r < m; r++) {
                pref[r] = pref[r - 1] + grid[r][c];
            }

            vector<vector<vector<int>>> cur(
                m, vector<vector<int>>(m, vector<int>(2, INT_MIN))
            );

            for (int r1 = m - 1; r1 >= 0; r1--) {
                for (int r2 = r1; r2 < m; r2++) {
                    int curCell = grid[r1][c];
                    int rangeSum = pref[r2] - (r1 > 0 ? pref[r1 - 1] : 0);

                    for (int moved = 1; moved >= 0; moved--) {
                        int ans = (r1 == r2 ? curCell : 0) + next[r1][r2];

                        if (r1 < r2) {
                            ans = max(ans, rangeSum);
                            if (moved == 0) {
                                if (r1 > 0) ans = max(ans, curCell);
                                if (r2 < m - 1) ans = max(ans, grid[r2][c]);
                            }
                        } else if (moved == 0 && m > 1) {
                            ans = max(ans, curCell);
                        }

                        if (r1 < r2) {
                            ans = max(ans, cur[r1 + 1][r2][1]);
                            ans = max(ans, cur[r1][r2 - 1][1]);
                        }

                        cur[r1][r2][moved] = ans;
                    }
                }
            }

            // Copy moved == 0 states into next for column c - 1
            for (int r1 = 0; r1 < m; r1++) {
                for (int r2 = r1; r2 < m; r2++) {
                    next[r1][r2] = cur[r1][r2][0];
                }
            }
        }

        return next[0][m - 1];
    }
};
// Optimal Kadane's Algorithm
// Time:- O(mn)
// Space:- O(1)
class Solution {
public:
    // ---------------- GEOMETRIC OBSERVATIONS ----------------
    //
    // 1. WHY NO L-SHAPES (Shared cells must lie in a single row or single column):
    //    - Player 1 moves Right / Down -> col increases, row INCREASES.
    //    - Player 2 moves Right / Up   -> col increases, row DECREASES.
    //    - Pick any two shared cells (rA, cA) and (rB, cB) with cA < cB.
    //      Both players must visit (rA, cA) before (rB, cB).
    //      For P1 to reach (rB, cB): rB >= rA.
    //      For P2 to reach (rB, cB): rB <= rA.
    //      Therefore rA == rB. So shared cells across different columns MUST be in the same row.
    //      If all shared cells are in the same column, they form a vertical line.
    //      Thus, the shared region can never bend into an L-shape.
    //
    // 2. WHY THERE CAN'T BE ANY GAPS (Shared cells must be contiguous):
    //    - Suppose both players share (r, c1) and (r, c2) in the same row.
    //    - If P1 drops below row r after (r, c1), they can never move up to reach (r, c2).
    //    - If P2 climbs above row r after (r, c1), they can never move down to reach (r, c2).
    //    - So both must walk straight right through every cell between c1 and c2.
    //    - Same logic applies vertically in a single column.
    //    - Therefore, shared cells always form a contiguous subarray of a row or column.
    //
    // 3. WHY LENGTH >= 2 WORKS ANYWHERE, BUT LENGTH 1 ONLY WORKS IN THE INTERIOR:
    //    - Interior cell (1 <= r <= m - 2 and 1 <= c <= n - 2):
    //      P1 can pass straight Down through it while P2 passes straight Right through it,
    //      crossing like a '+' sign and sharing ONLY that 1 cell.
    //    - Border cell (top/bottom row or left/right column):
    //      There is a wall on at least one side, so they cannot cross like a '+'.
    //      One player is forced to share either the entry edge or exit edge with the other,
    //      guaranteeing at least 2 shared cells.
    //    - Any horizontal/vertical segment of length >= 2 (even on the border):
    //      Always valid, because one player can enter/exit along the segment while the other
    //      breaks away perpendicularly at the opposite end.
    //
    // --------------------------------------------------------

    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        // Edge case: 1-row or 1-column grid
        // Neither player has any choice—both are forced onto the exact same path,
        // so every cell in the grid is shared.
        if (m == 1 || n == 1) {
            int total = 0;
            for (int r = 0; r < m; r++) {
                for (int c = 0; c < n; c++) {
                    total += grid[r][c];
                }
            }
            return total;
        }

        int ans = INT_MIN;

        // 1. Best contiguous horizontal segment of length >= 2 in each row
        for (int r = 0; r < m; r++) {
            // prevMax = max subarray sum (length >= 1) ending at column c - 1
            int prevMax = grid[r][0];
            for (int c = 1; c < n; c++) {
                // Adding grid[r][c] to prevMax guarantees length >= 2
                ans = max(ans, prevMax + grid[r][c]);
                // Standard Kadane update for the next column
                prevMax = max(grid[r][c], prevMax + grid[r][c]);
            }
        }

        // 2. Best contiguous vertical segment of length >= 2 in each column
        for (int c = 0; c < n; c++) {
            // prevMax = max subarray sum (length >= 1) ending at row r - 1
            int prevMax = grid[0][c];
            for (int r = 1; r < m; r++) {
                // Adding grid[r][c] to prevMax guarantees length >= 2
                ans = max(ans, prevMax + grid[r][c]);
                // Standard Kadane update for the next row
                prevMax = max(grid[r][c], prevMax + grid[r][c]);
            }
        }

        // 3. Best single strictly interior cell (valid '+' crossing)
        for (int r = 1; r < m - 1; r++) {
            for (int c = 1; c < n - 1; c++) {
                ans = max(ans, grid[r][c]);
            }
        }

        return ans;
    }
};
