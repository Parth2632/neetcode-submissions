class Solution {
public:
    void visit(vector<vector<int>>& grid,
               queue<pair<int,int>>& q,
               int i, int j, int dist) {

        // Check boundaries
        if(i < 0 || j < 0 ||
           i >= grid.size() || j >= grid[0].size()) {
            return;
        }

        // Skip walls, gates and already visited cells
        if(grid[i][j] != INT_MAX) {
            return;
        }

        grid[i][j] = dist;  // Mark distance and visited
        q.push({i,j});      // Add to BFS queue
    }

    void islandsAndTreasure(vector<vector<int>>& grid) {

        queue<pair<int,int>> q;

        // Add ALL gates (0) to the queue initially
        for(int i = 0; i < grid.size(); i++) {
            for(int j = 0; j < grid[0].size(); j++) {
                if(grid[i][j] == 0) {
                    q.push({i,j});
                }
            }
        }

        // FIX 1: Process the entire queue, not just one element.
        while(!q.empty()) {

            auto [i,j] = q.front();
            q.pop();

            // FIX 2: Calculate distance from the current cell.
            int dist = grid[i][j] + 1;

            // Visit all four neighbours
            visit(grid, q, i+1, j, dist);
            visit(grid, q, i-1, j, dist);
            visit(grid, q, i, j+1, dist);
            visit(grid, q, i, j-1, dist);
        }
    }
};