https://leetcode.com/problems/find-the-maximum-sequence-value-of-array/


class Solution {
public:
    int maxValue(vector<int>& nums, int k) {

        int n = nums.size();
        int m = 128;

        vector<vector<vector<bool>>> prefix(
            n + 1,
            vector<vector<bool>>(
                k + 1,
                vector<bool>(m, false)
            )
        );

        vector<vector<vector<bool>>> suffix(
            n + 1,
            vector<vector<bool>>(
                k + 1,
                vector<bool>(m, false)
            )
        );

        // Base case
        prefix[0][0][0] = true;

        // Prefix DP: Left to Right
        for (int i = 0; i < n; i++) {

            for (int j = 0; j <= k; j++) {

                for (int val = 0; val < m; val++) {

                    if (!prefix[i][j][val])
                        continue;

                    // Don't take
                    prefix[i + 1][j][val] = true;

                    // Take
                    if (j < k) {

                        int newOR = val | nums[i];

                        prefix[i + 1][j + 1][newOR] = true;
                    }
                }
            }
        }

        // Base case
        suffix[n][0][0] = true;

        // Suffix DP: Right to Left
        for (int i = n - 1; i >= 0; i--) {

            for (int j = 0; j <= k; j++) {

                for (int val = 0; val < m; val++) {

                    if (!suffix[i + 1][j][val])
                        continue;

                    // Don't take
                    suffix[i][j][val] = true;

                    // Take
                    if (j < k) {

                        int newOR = val | nums[i];

                        suffix[i][j + 1][newOR] = true;
                    }
                }
            }
        }

        // Combine Prefix and Suffix
        int ans = 0;

        for (int i = k; i <= n - k; i++) {

            for (int leftOR = 0; leftOR < m; leftOR++) {

                if (!prefix[i][k][leftOR])
                    continue;

                for (int rightOR = 0; rightOR < m; rightOR++) {

                    if (!suffix[i][k][rightOR])
                        continue;

                    ans = max(ans, leftOR ^ rightOR);
                }
            }
        }

        return ans;
    }
};
