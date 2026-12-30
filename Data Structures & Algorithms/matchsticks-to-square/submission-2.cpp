
class Solution {
public:
    bool helper(vector<int>& matchsticks, vector<int>& sides, int i, int side) {

        // Base case: All matchsticks have been placed.
        // Since no side exceeds the target and total sum = 4 * side,
        // all four sides must be equal to the target.
        if (i == matchsticks.size()) {
            return true;
        }

        // Try placing the current matchstick on each of the 4 sides.
        for (int j = 0; j < 4; j++) {

            // If adding this matchstick exceeds the target,
            // we cannot place it on this side.
            if (sides[j] + matchsticks[i] > side) {
                continue;
            }

            // Choose: Place the matchstick on side j.
            sides[j] += matchsticks[i];

            // Explore whether this choice leads to a solution.
            if (helper(matchsticks, sides, i + 1, side)) {
                return true;
            }

            // Backtrack: Undo the previous choice.
            sides[j] -= matchsticks[i];

            // Optimization:
            // If this side was empty and placing the matchstick
            // didn't work, trying another empty side is redundant.
            if (sides[j] == 0) {
                break;
            }
        }

        // No valid arrangement was found.
        return false;
    }

    bool makesquare(vector<int>& matchsticks) {

        // Calculate the total length of all matchsticks.
        int sum = 0;
        for (auto &x : matchsticks) {
            sum += x;
        }

        // The total length must be divisible by 4.
        if (sum % 4 != 0) {
            return false;
        }

        // Target length of each side.
        int side = sum / 4;

        // Sort matchsticks in descending order.
        // Placing larger matchsticks first improves pruning.
        sort(matchsticks.rbegin(), matchsticks.rend());

        // If the largest matchstick exceeds the target,
        // forming a square is impossible.
        if (matchsticks[0] > side) {
            return false;
        }

        // Initially, all four sides have length zero.
        vector<int> sides(4, 0);

        // Start placing matchsticks from index 0.
        return helper(matchsticks, sides, 0, side);
    }
};
