// https://leetcode.com/problems/count-sequences-to-k/

class Solution {
public:
    

    int fun(int i, long long p, long long q,
            vector<int>& nums, long long k,map<tuple<int,long long,long long>, int> &dp) {

        if (i == nums.size()) {
            return (p == k && q == 1);
        }

        auto key = make_tuple(i, p, q);

        if (dp.count(key)) {
            return dp[key];
        }

        long long x = nums[i];
        

        // 1. Leave unchanged
        int nothing =  fun(i + 1, p, q, nums, k,dp);

        // 2. Multiply: (p * x) / q
        long long g1 = gcd(p * x, q);

        int multiply =  fun(i + 1,
                   (p * x) / g1,
                   q / g1, nums, k,dp);

        // 3. Divide: p / (q * x)
        long long g2 = gcd(p, q * x);

        int divide = fun(i + 1,
                   p / g2,
                   (q * x) / g2, nums, k,dp);

        return dp[key] = multiply + divide + nothing;
    }

    int countSequences(vector<int>& nums, long long k) {
        map<tuple<int,long long,long long>, int> dp;
        return fun(0, 1, 1, nums, k,dp);
    }
};
