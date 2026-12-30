class Solution {
public:
    bool valid(int n, int i, int j, vector<string>& board){
        if(i>=n || j>=n || i<0 || j<0){
            return false;
        }
        for(int row=i-1; row>=0; row--){          // MISTAKE: had i>=0, i--
            if(board[row][j]=='Q'){               // MISTAKE: checked board[i][j]
                return false;
            }
        }
        for(int row=i-1, col=j-1; row>=0 && col>=0; row--, col--){
            if(board[row][col]=='Q'){             // MISTAKE: same
                return false;
            }
        }
        for(int row=i-1, col=j+1; row>=0 && col<n; row--, col++){
            if(board[row][col]=='Q'){             // MISTAKE: same
                return false;
            }
        }
        return true;
    }

    void helper(int n, int i, vector<vector<string>>& ans, vector<string>& board){
        if(i==n){
            ans.push_back(board);
            return;
        }
        for(int j=0; j<n; j++){                   // j is made here, no need to pass it
            if(valid(n,i,j,board)){
                board[i][j] = 'Q';
                helper(n,i+1,ans,board);          // MISTAKE: arguments were swapped
                board[i][j] = '.';
            }
        }
    }

    int totalNQueens(int n) {
        vector<vector<string>> ans;
        vector<string> board(n, string(n,'.'));
        helper(n,0,ans,board);
        return ans.size();                        // MISTAKE: had board.size()
    }
};