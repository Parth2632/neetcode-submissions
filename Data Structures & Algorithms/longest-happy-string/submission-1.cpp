
class Solution {
public:
    string longestDiverseString(int a, int b, int c) {

        priority_queue<pair<int,char>> pq;

        // MISTAKE 1:
        // Don't push characters with frequency 0.
        // They should not be considered for selection.

        if(a > 0) pq.push({a,'a'});
        if(b > 0) pq.push({b,'b'});
        if(c > 0) pq.push({c,'c'});

        // Stores {remaining frequency, character}
        queue<pair<int,char>> q;

        // Stores when the character becomes available again
        queue<int> cooldown;

        int time = 0;
        string ans = "";

        char prev = '#';
        int count = 0;

        while(!pq.empty() || !q.empty()) {

            time++;

            // FIRST: Process from priority queue
            if(!pq.empty()) {

                auto top = pq.top();

                // MISTAKE 2:
                // You were popping only when count >= 2.
                // We must ALWAYS pop after selecting a character,
                // otherwise the same character stays in the heap.

                pq.pop();

                top.first--;

                ans += top.second;

                // Track consecutive occurrences
                if(prev == top.second) {
                    count++;
                }
                else {
                    prev = top.second;
                    count = 1;
                }

                if(top.first > 0) {

                    if(count >= 2) {

                        // MISTAKE 3:
                        // After using the same character twice
                        // consecutively, it must enter cooldown.

                        q.push({top.first, top.second});
                        cooldown.push(time + 1);
                    }
                    else {

                        // MISTAKE 4:
                        // If it has appeared only once consecutively,
                        // it can still be selected again.

                        pq.push({top.first, top.second});
                    }
                }
            }

            // SECOND: Release character from cooldown

            if(!q.empty() && cooldown.front() <= time) {

                auto p = q.front();
                q.pop();

                cooldown.pop();

                pq.push({p.first, p.second});
            }

            // MISTAKE 5:
            // Without this condition, we can enter an infinite loop.
            //
            // If pq is empty, no character is currently available.
            // If q is not empty, only cooldown characters remain.
            // We cannot wait for the same character and use it again,
            // because the previous two characters are identical.
            //
            // Therefore, no further valid character can be added.

            if(pq.empty() && !q.empty()) {
                break;
            }
        }

        return ans;
    }
};

