class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        // sort by pickup point (index 1)
        sort(trips.begin(), trips.end(), [](vector<int>& a, vector<int>& b) {
            return a[1] < b[1];
        });

        priority_queue<pair<int,int>, vector<pair<int,int>>,
                       greater<pair<int,int>>> pq; // {drop point, passengers}

        int curr = 0;
        int i = 0;
        int n = trips.size();

        while(i < n) {
            int dist = trips[i][1]; // next pickup point

            // drop passengers whose trips have ended
            while(!pq.empty() && pq.top().first <= dist) {
                curr -= pq.top().second;
                pq.pop();
            }

            // pick up
            curr += trips[i][0];
            if(curr > capacity) return false;

            pq.push({trips[i][2], trips[i][0]});
            i++;
        }

        return true;
    }
};