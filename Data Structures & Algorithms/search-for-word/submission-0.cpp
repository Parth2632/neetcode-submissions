
class Solution {
public:
    bool helper(vector<vector<char>>& board, int i, int j,
                string& word, int k) {

        if (k == word.size()) {
            return true;
        }

        if (i < 0 || j < 0 ||
            i >= board.size() || j >= board[0].size() ||
            board[i][j] != word[k]) {
            return false;
        }

        char temp = board[i][j];
        board[i][j] = '#';

        bool found =
            helper(board, i, j + 1, word, k + 1) ||
            helper(board, i, j - 1, word, k + 1) ||
            helper(board, i + 1, j, word, k + 1) ||
            helper(board, i - 1, j, word, k + 1);

        board[i][j] = temp;

        return found;
    }

    bool exist(vector<vector<char>>& board, string word) {

        int n = board.size();
        int m = board[0].size();

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {

                if (helper(board, i, j, word, 0)) {
                    return true;
                }
            }
        }

        return false;
    }
};

