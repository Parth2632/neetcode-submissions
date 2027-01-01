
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

        if(grid.empty() || grid[0].empty()) return;

        queue<pair<int,int>> q;

        // Add ALL gates (0) to the queue initially
        for(int i = 0; i < grid.size(); i++) {
            for(int j = 0; j < grid[0].size(); j++) {
                if(grid[i][j] == 0) {
                    q.push({i,j});
                }
            }
        }

        // Start distance from 0 (all gates)
        int dist = 0;

        while(!q.empty()) {

            // FIX 1: Capture the current level size
            int size = q.size();

            // FIX 2: Process only nodes belonging to this level
            for(int k = 0; k < size; k++) {

                auto [i,j] = q.front();
                q.pop();

                // Visit all four neighbours with next-level distance
                visit(grid, q, i+1, j, dist+1);
                visit(grid, q, i-1, j, dist+1);
                visit(grid, q, i, j+1, dist+1);
                visit(grid, q, i, j-1, dist+1);
            }

            // FIX 3: Increment distance after completing a level
            dist++;
        }
    }
};
