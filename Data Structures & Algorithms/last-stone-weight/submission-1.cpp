class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int>pq;
        int x,y;
        for(int i=0; i<stones.size(); i++){
            pq.push(stones[i]);
        }
        while(pq.size()>1){
            auto x = pq.top();
            pq.pop();
            auto y = pq.top();
            pq.pop();
            if(x>y){
                pq.push(x-y);
            }
            else if(x<y){
                pq.push(y-x);
            }
        }
        if(pq.empty()){
            return 0;
        }
        return pq.top();
    }
};
