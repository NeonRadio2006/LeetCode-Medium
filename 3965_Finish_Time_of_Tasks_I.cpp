// 1.DFS Approach
class Solution {
public:
    long long dfs(int i,vector<vector<int>>&adj,vector<int>& baseTime){
        // If this is a leaf node then return it's base time
        if(adj[i].empty()){
            return baseTime[i];
        }
        // e denotes earliest
        // l denotes latest
        long long e=LLONG_MAX;
        long long l=LLONG_MIN;
        // Go through every child of node i before calculating answer for node i
        for(int c:adj[i]){
            long long t=dfs(c,adj,baseTime);
            e=min(e,t);
            l=max(l,t);
        }
        // Return answer for node i
        return 2*l-e+baseTime[i];
    }
    long long finishTime(int n, vector<vector<int>>& edges, vector<int>& baseTime) {
        // Construct the adjacency list
        vector<vector<int>>adj(n);
        for(auto& e:edges){
            adj[e[0]].push_back(e[1]);
        }
        // return the answer
        return dfs(0,adj,baseTime);
    }
};
// 2.BFS Approach
class Solution {
public:
    long long finishTime(int n, vector<vector<int>>& edges, vector<int>& baseTime) {
        // Construct the adjacency list
        vector<vector<int>>adj(n);
        for(auto& e:edges){
            adj[e[0]].push_back(e[1]);
        }
        // order denotes the reverse order of nodes that should be processed
        vector<int>order;
        // Queue for BFS
        queue<int>q;
        // Standard BFS
        q.push(0);
        while(!q.empty()){
            int node=q.front();
            q.pop();
            order.push_back(node);
            for(int c:adj[node]){
                q.push(c);
            }
        }
        // time[node] denotes fiish time of that node
        vector<long long>time(n);
        for(int i=n-1;i>=0;i--){
            int node=order[i];
            // If this is leaf node then just store the base time
            if(adj[node].empty()){
                time[node]=baseTime[node];
                continue;
            }
            // e denotes earliest
            // l denotes latest
            long long e=LLONG_MAX;
            long long l=LLONG_MIN;
            // Go through every child of node i before calculating answer for node i
            for(int c:adj[node]){
                e=min(e,time[c]);
                l=max(l,time[c]);
            }
            // Return answer for node i
            time[node]=2*l-e+baseTime[i];
        }
        // return the answer
        return time[0];
    }
};
