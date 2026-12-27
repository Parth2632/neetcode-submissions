
class Solution {
public:
    string reorganizeString(string s) {

        unordered_map<char,int> freq;

        for(auto &x : s) {
            freq[x]++;
        }

        // MISTAKE 1:
        // priority_queue<unordered_map<int,char>> pq;
        // Wrong container. We need {frequency, character}.

        priority_queue<pair<int,char>> pq;

        // MISTAKE 2:
        // Your original queue<pair<int,int>> q;
        // We need to store {frequency, character}.

        queue<pair<int,char>> q;

        // Separate queue to track cooldown time.
        queue<int> cooldown;

        for(auto &y : freq) {

            // MISTAKE 3:
            // You used x.second and x.first instead of y.
            pq.push({y.second, y.first});
        }

        // Check if rearrangement is possible
        int maxi = 0;

        for(auto &x : freq) {
            maxi = max(maxi, x.second);
        }

        if(maxi > (s.size() + 1) / 2) { //if aadhe se zyada ek hi hai then not possible
            return "";
        }

        int time = 0;
        string ans = "";

        while(!pq.empty() || !q.empty()) {

            time++;

            // FIRST: Process from priority queue
            // The actual task/character processing happens in pq.

            if(!pq.empty()) {

                auto top = pq.top();
                pq.pop();

                top.first--;

                ans += top.second;

                if(top.first > 0) {

                    // MISTAKE 4:
                    // You originally used time + 1.
                    //
                    // ACTUALLY, with our current ordering,
                    // time + 1 is CORRECT.
                    //
                    // We process pq first, then check q.
                    // So the character becomes available
                    // in the next iteration.

                    q.push({top.first, top.second});
                    cooldown.push(time + 1);
                }
            }

            // SECOND: Check cooldown queue

            // MISTAKE 5:
            // You wrote !q.empty without parentheses.
            // Correct: !q.empty()

            // MISTAKE 6:
            // You originally checked q.front().second <= time.
            // But second stores the CHARACTER.
            // Cooldown time is stored in the separate queue.

            if(!q.empty() && cooldown.front() <= time) {

                auto p = q.front();
                q.pop();

                cooldown.pop();

                // MISTAKE 7:
                // You previously extracted only the frequency.
                // We need both frequency and character.

                pq.push({p.first, p.second});
            }
        }

        // MISTAKE 8:
        // If we cannot arrange the entire string,
        // return an empty string.

        if(ans.size() != s.size()) {
            return "";
        }

        return ans;
    }
};
