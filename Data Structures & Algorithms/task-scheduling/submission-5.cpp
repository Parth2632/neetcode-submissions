class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        unordered_map<char,int>freq;
        for(char task: tasks){
            freq[task]++;
        }
        priority_queue<int>pq;
        for(auto &it : freq){
            pq.push(it.second); 
        }
        queue<pair<int,int>>cooldown; // stores frequency and time
        int time = 0;
        while(!pq.empty() || !cooldown.empty()){
            time++;
            if(!pq.empty()){
                auto top = pq.top();
                pq.pop();
                top--;
                if(top>0){
                    cooldown.push({top,time + n});
                }
            }
            if(!cooldown.empty() && cooldown.front().second == time ){
                auto p = cooldown.front().first;
                cooldown.pop();
                pq.push(p);
            }
        }
    return time; 
    }
};