class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        vector<pair<int,int>> projects;

        for(int i = 0; i < profits.size(); i++) {
            projects.push_back({capital[i], profits[i]});
            // [FIX] capitals -> capital (parameter name)
        }

        sort(projects.begin(), projects.end());

        priority_queue<int> pq; // max heap
        int idx = 0;

        while(k--) {
            while(idx < projects.size() && projects[idx].first <= w) {
                pq.push(projects[idx].second);
                // [FIX] pq.push_back() -> pq.push()
                idx++;
            }

            if(pq.empty()) {
                break;
            }

            w += pq.top();
            pq.pop();
        }

        return w;
    } //we don't add every project to the heap immediately. We add every project as soon as it becomes affordable.
};