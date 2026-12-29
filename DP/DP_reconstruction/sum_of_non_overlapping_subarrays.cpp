https://leetcode.com/problems/maximum-sum-of-3-non-overlapping-subarrays/

// it is just like finding the largest sum with non overlapping subarray
// but we need to find the subarray but reconstructing the subarray again



// class Solution {
// public:

//     void fun(int i,vector<pair<int,int>>&v, vector<int>&curr,vector<vector<int>>&ans,int k){
//         if(curr.size()==3){
//             ans.push_back(curr);
//         }
//         if(i>=v.size()){
//             return ;
//         }
        
//         curr.push_back(v[i].second);
//         // cout<<"1 - "<<curr.size()<<endl;
//         fun(i+k,v,curr,ans,k);
//         curr.pop_back();
//         // cout<<"2 - "<<curr.size()<<endl;
//         // cout<<"ans - "<<ans.size()<<endl;
//         fun(i+1,v,curr,ans,k);
//     }

//     vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
//         int sum=0;
//         for(int i=0;i<k;i++){
//             sum+=nums[i];
//         }
//         unordered_map<int,int>mp;
//         mp[0]=sum;
//         vector<pair<int,int>>v;
//         v.push_back({sum,0});
//         cout<<sum<<" "<<0<<endl;
//         for(int i=1;i<=nums.size()-k;i++){
//             sum=sum+nums[i+k-1]-nums[i-1];
//             v.push_back({sum,i});
//             mp[i]=sum;
//             cout<<sum<<" "<<i<<endl;

//         }
        
//         vector<int>curr;
//         vector<vector<int>>ans;
//         fun(0,v,curr,ans,k);

//         vector<int>res;
//         res = ans[0];
    
//         int maxi=mp[ans[0][0]]+mp[ans[0][1]]+mp[ans[0][2]];
//         cout<<maxi<<" "<<ans[0][0]<<" "<<ans[0][1]<<" "<<ans[0][2]<<endl;
//         for(int i=1;i<ans.size();i++){
//             int sum1=0;
//             for(int j=0;j<ans[i].size();j++){
//                 sum1+=mp[ans[i][j]]; 
//             }
//             if(maxi<sum1){
//                 maxi=sum1;
//                 res = ans[i];
//                 cout<<maxi<<" "<<ans[i][0]<<" "<<ans[i][1]<<" "<<ans[i][2]<<endl;
//             }

//             cout<<endl;
//         }

//         return res;

//     }
// };

class Solution {
public:
    vector<vector<int>> dp;
    vector<int> windowSum;
    int k;

    int fun(int i, int count) {

        if (count == 3) return 0;

        if (i >= windowSum.size()) return -1e9;

        if (dp[i][count] != -1)
            return dp[i][count];

        // Take
        int take = windowSum[i] + fun(i + k, count + 1);

        // Skip
        int skip = fun(i + 1, count);

        return dp[i][count] = max(take, skip);
    }

    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int K) {

        k = K;
        windowSum.clear();

        int n = nums.size();
        int sum = 0;

        // Sliding window
        for (int i = 0; i < k; i++)
            sum += nums[i];

        windowSum.push_back(sum);

        for (int i = k; i < n; i++) {
            sum += nums[i] - nums[i - k];

            if (i - k + 1 + k <= n)
                windowSum.push_back(sum);
        }

        int m = windowSum.size();

        dp.assign(m + 1, vector<int>(4, -1));

        fun(0, 0);

        // for(int i=0;i<dp.size();i++){
        //     for(int j=0;j<dp[i].size();j++){
        //         cout<<dp[i][j]<< " ";
        //     }
        //     cout<<endl;
        // }

        // Reconstruct answer
        vector<int> ans;
        int i = 0, count = 0;

        while (count < 3 && i < m) {

            int take = windowSum[i] + fun(i + k, count + 1);
            int skip = fun(i + 1, count);

            if (take >= skip) {
                ans.push_back(i);
                i += k;
                count++;
            }
            else {
                i++;
            }
        }

        return ans;
    }
};


class Solution {
public:
    vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {

        // Best single, double and triple sequences
        int bestSeq = 0;

        vector<int> bestTwoSeq = {0, k};
        vector<int> bestThreeSeq = {0, k, 2 * k};

        // Calculate initial window sums
        int seqSum = 0;
        int seqTwoSum = 0;
        int seqThreeSum = 0;

        for (int i = 0; i < k; i++) {
            seqSum += nums[i];
            seqTwoSum += nums[i + k];
            seqThreeSum += nums[i + 2 * k];
        }

        // Best combined sums
        int bestSeqSum = seqSum;
        int bestTwoSum = seqSum + seqTwoSum;
        int bestThreeSum = seqSum + seqTwoSum + seqThreeSum;

        // Current window positions
        int seqIndex = 1;
        int twoSeqIndex = k + 1;
        int threeSeqIndex = 2 * k + 1;

        while (threeSeqIndex <= nums.size() - k) {

            // Update three sliding windows
            seqSum = seqSum - nums[seqIndex - 1]
                           + nums[seqIndex + k - 1];

            seqTwoSum = seqTwoSum - nums[twoSeqIndex - 1]
                                 + nums[twoSeqIndex + k - 1];

            seqThreeSum = seqThreeSum - nums[threeSeqIndex - 1]
                                     + nums[threeSeqIndex + k - 1];

            // Update best single window
            if (seqSum > bestSeqSum) {
                bestSeq = seqIndex;
                bestSeqSum = seqSum;
            }

            // Update best two windows
            if (seqTwoSum + bestSeqSum > bestTwoSum) {
                bestTwoSeq = {bestSeq, twoSeqIndex};
                bestTwoSum = seqTwoSum + bestSeqSum;
            }

            // Update best three windows
            if (seqThreeSum + bestTwoSum > bestThreeSum) {
                bestThreeSeq = bestTwoSeq;
                bestThreeSeq.push_back(threeSeqIndex);

                bestThreeSum = seqThreeSum + bestTwoSum;
            }

            // Move all three windows
            seqIndex++;
            twoSeqIndex++;
            threeSeqIndex++;
        }

        return bestThreeSeq;
    }
};