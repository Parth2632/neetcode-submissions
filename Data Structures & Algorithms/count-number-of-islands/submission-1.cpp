class Solution {
public:
    int dfs(vector<vector<char>>& grid, int i, int j) {

        if(i < 0 || j < 0 || i >= grid.size() || j >= grid[0].size())
            return 0;

        if(grid[i][j] == '0') return 0;

        // FIX 1: Use i and j instead of r and c.
        grid[i][j] = '0';

        return dfs(grid,i+1,j)
             + dfs(grid,i-1,j)
             + dfs(grid,i,j+1)
             + dfs(grid,i,j-1);
    }

    int numIslands(vector<vector<char>>& grid) {
        int count = 0;

        for(int i = 0; i < grid.size(); i++) {
            for(int j = 0; j < grid[0].size(); j++) {

                // FIX 2: Use '1' instead of "1".
                if(grid[i][j] == '1') {
                    count++;

                    // FIX 3: Don't return. Just call DFS
                    // to mark the entire island as visited.
                    dfs(grid,i,j);
                }
            }
        }

        return count;
    }
};