**&#xA0;Relic Arrangement:** Given `N` relics with values `value[i]` and position constraints `c[i]`, arrange them to maximize the total value, subject to each relic being placed at a position `<= c[i]`.



long long maxRelicValue(vector<int>& value, vector<int>& c) {

    int n = value.size();

    vector<pair<int,int>> relics;

    for(int i = 0; i < n; i++) {
        relics.push_back({c[i], value[i]});
    }

    sort(relics.begin(), relics.end());

    priority_queue<int, vector<int>, greater<int>> pq;

    long long ans = 0;

    for(auto [deadline, val] : relics) {

        pq.push(val);
        ans += val;

        if(pq.size() > deadline) {
            ans -= pq.top();
            pq.pop();
        }
    }

    return ans;
}
