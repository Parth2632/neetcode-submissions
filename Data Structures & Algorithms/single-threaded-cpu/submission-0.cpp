
class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {

        // MISTAKE 1:
        // sort(getOrder.begin(), getOrder.end());
        // getOrder is a function, not a container.
        // We need to sort tasks by enqueue time while
        // preserving their original indices.

        int n = tasks.size();

        vector<vector<int>> arr;

        for(int i = 0; i < n; i++) {
            arr.push_back({tasks[i][0], tasks[i][1], i});
        }

        sort(arr.begin(), arr.end());

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        int time = 0;
        int i = 0; // Tracks tasks not yet added to heap

        vector<int> ans;

        // MISTAKE 2:
        // while(!pq.empty() || !q.empty())
        // q doesn't exist.
        // We continue while tasks remain OR heap isn't empty.

        while(!pq.empty() || i < n) {

            // MISTAKE 3:
            // You were pushing every task into the heap initially.
            // But only tasks with enqueueTime <= current time
            // are allowed to enter the heap.

            // MISTAKE 4:
            // time++ is incorrect.
            // If heap is empty, jump directly to the next
            // task's enqueue time.

            if(pq.empty() && time < arr[i][0]) {
                time = arr[i][0];
            }

            // Push all currently available tasks
            while(i < n && arr[i][0] <= time) {
                pq.push({arr[i][1], arr[i][2]});
                i++;
            }

            // MISTAKE 5:
            // We should execute the task with minimum
            // processing time, not simply process all tasks.

            auto top = pq.top().second;

            // MISTAKE 6:
            // time += pq.top().first();
            // first is a data member, not a function.
            // Also, time advances by processing duration,
            // not by 1.

            time += pq.top().first;

            pq.pop();

            ans.push_back(top);
        }

        return ans;
    }
};
