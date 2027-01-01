
class Solution {
public:
    void helper(vector<vector<int>>& grid, int i, int j,
                queue<pair<int,int>>& q, int& fresh) {

        // FIX 1: j >= grid[0].size(), not j > grid[0].size()
        if(i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size()) {
            return;
        }

        // FIX 2: Only fresh oranges (1) should become rotten.
        // Empty cells (0) must remain untouched.
        if(grid[i][j] != 1) return;

        grid[i][j] = 2; // Mark as rotten immediately to avoid revisiting.
        fresh--;        // One fresh orange has become rotten.

        // FIX 3: queue uses push(), not push_back().
        q.push({i,j});
    }

    int orangesRotting(vector<vector<int>>& grid) {

        // FIX 4: Handle an empty grid.
        if(grid.empty() || grid[0].empty()) return 0;

        queue<pair<int,int>> q;
        int fresh = 0;

        for(int i = 0; i < grid.size(); i++) {
            for(int j = 0; j < grid[0].size(); j++) {

                if(grid[i][j] == 2) {
                    // FIX 5: Add all initially rotten oranges.
                    q.push({i,j});
                }
                else if(grid[i][j] == 1) {
                    fresh++; // Count fresh oranges.
                }
            }
        }

        // FIX 6: No fresh oranges means no time is needed.
        if(fresh == 0) return 0;

        int time = 0;

        // FIX 7: Process BFS level by level.
        while(!q.empty() && fresh > 0) {

            int size = q.size();

            for(int k = 0; k < size; k++) {

                // FIX 8: queue uses front(), not top().
                auto [i,j] = q.front();
                q.pop();

                helper(grid, i+1, j, q, fresh);
                helper(grid, i-1, j, q, fresh);
                helper(grid, i, j+1, q, fresh);
                helper(grid, i, j-1, q, fresh);
            }

            // One minute passes after processing one complete BFS level.
            time++;
        }

        // FIX 9: Some fresh oranges might be unreachable.
        return fresh == 0 ? time : -1;
    }
};
