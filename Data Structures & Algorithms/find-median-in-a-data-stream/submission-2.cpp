class MedianFinder {
public:
    priority_queue<int> pq1; // left half (max heap)
    priority_queue<int, vector<int>, greater<int>> pq2; // right half (min heap)

    MedianFinder() {}

    void addNum(int num) {
        // Insert into the appropriate half.
        if(pq1.empty() || num <= pq1.top()) {
            pq1.push(num);
        }
        else {
            pq2.push(num);
        }

        // Keep left half equal in size or one element larger.
        if(pq1.size() < pq2.size()) {
            pq1.push(pq2.top());
            pq2.pop();
        }
        else if(pq1.size() > pq2.size() + 1) {
            pq2.push(pq1.top());
            pq1.pop();
        }
    }

    double findMedian() {
        // Odd number of elements: left half has the extra element.
        if(pq1.size() > pq2.size()) {
            return pq1.top();
        }

        // Even number of elements.
        return (pq1.top() + pq2.top()) / 2.0;
    }
};