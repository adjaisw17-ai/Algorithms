// Eulerian Path: Visits every edge once; starts and ends at different vertices (or the same vertex).

// Key Rules for Directed Eulerian Path
// 1. Start node: The unique vertex with outdeg[u] - indeg[u] == 1. 
// 2. If none exists (all indeg == outdeg), it's an Eulerian circuit and any vertex with outdeg > 0 can start.

// This question is https://leetcode.com/problems/valid-arrangement-of-pairs/?envType=daily-question&envId=2026-12-06
// 2097. Valid Arrangement of Pairs on Leetcode

// End node: The unique vertex with indeg[u] - outdeg[u] == 1.

class Solution {
public:
    void dfs(unordered_map<int,vector<int>>& adj,vector<vector<int>>& ans,int node){
        while(!adj[node].empty()){
            auto x = adj[node].back();
            adj[node].pop_back();
            dfs(adj,ans,x);
            ans.push_back({node,x});
        }
        return;
    }
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int,int> degree;
        unordered_map<int,vector<int>> adj;
        for(auto& x:pairs){
            adj[x[0]].push_back(x[1]);
            degree[x[0]]--;
            degree[x[1]]++;
        }
        
        int min_deg=2,v;
        for(auto x:degree){
            if(x.second<min_deg){
                min_deg=x.second;
                v=x.first;
                if(min_deg==-1) break;
            }
        }
        vector<vector<int>> ans;
        dfs(adj,ans,v);
        reverse(ans.begin(),ans.end());
        return ans;
    }
};
