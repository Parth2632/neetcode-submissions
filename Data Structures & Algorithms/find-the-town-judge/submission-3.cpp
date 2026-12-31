class Solution {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<vector<int>> adj(n+1);

        vector<int> indegree(n+1, 0); 
        // n+1 because nodes are numbered from 1 to n.

        for(auto &t : trust) {
            adj[t[0]].push_back(t[1]); // t[0] -> t[1]
            indegree[t[1]]++;
        }

        // FIX: Start from 1, not 0.
        // People are numbered from 1 to n.
        for(int i = 1; i <= n; i++) {

            // Judge must trust nobody (outdegree = 0)
            // and everybody else must trust the judge (indegree = n-1).
            if(adj[i].empty() && indegree[i] == n-1) {
                return i;
            }
        }

        return -1;
    }
};