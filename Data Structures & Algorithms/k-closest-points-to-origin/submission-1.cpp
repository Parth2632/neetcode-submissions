class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<int,int>> pq;          // {distance, index}

        for (int i = 0; i < points.size(); i++) {
            int x = points[i][0], y = points[i][1];
            int dist = x*x + y*y;
            pq.push({dist, i});
            if (pq.size() > k) pq.pop();           // farthest one leaves
        }

        vector<vector<int>> ans;
        while (!pq.empty()) {
            int i = pq.top().second;               // index of the point
            ans.push_back(points[i]);
            pq.pop();
        }
        return ans;
    }
};