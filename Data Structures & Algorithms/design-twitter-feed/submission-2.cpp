
class Twitter {
public:
    Twitter() {}

    int time = 0;

    unordered_map<int, vector<pair<int,int>>> freq;
    // Stores: userId -> {{timestamp, tweetId}, ...}

    // MISTAKE 1:
    // vector<int, unordered_set<int>> subs;
    //
    // vector's second template argument is an allocator,
    // not another container.
    //
    // CORRECT:
    unordered_map<int, unordered_set<int>> subs;
    // Stores: followerId -> {followeeId, ...}

    void postTweet(int userId, int tweetId) {
        time++;
        freq[userId].push_back({time, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        vector<pair<int,int>> tweets;

        // Add user's own tweets
        for(auto &tweet : freq[userId]) {
            tweets.push_back(tweet);
        }

        // Add tweets from followed users
        for(auto &sub : subs[userId]) {
            for(auto &tweet : freq[sub]) {
                tweets.push_back(tweet);
            }
        }

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        vector<int> ans;

        for(int i = 0; i < tweets.size(); i++) {
            pq.push(tweets[i]);

            if(pq.size() > 10) {
                pq.pop();
            }
        }

        while(!pq.empty()) {
            ans.push_back(pq.top().second);
            pq.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }

    void follow(int followerId, int followeeId) {

        // MISTAKE 2:
        // subs[followerId].push_back(followeeId);
        //
        // unordered_set does not have push_back().
        // Use insert() instead.
        //
        // MISTAKE 3:
        // Must prevent a user from following themselves.

        if(followerId != followeeId) {
            subs[followerId].insert(followeeId);
        }
    }

    void unfollow(int followerId, int followeeId) {

        // CORRECT:
        // erase() works with unordered_set.
        subs[followerId].erase(followeeId);
    }
};

