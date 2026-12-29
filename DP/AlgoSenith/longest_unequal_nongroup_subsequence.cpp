https://leetcode.com/problems/longest-unequal-adjacent-groups-subsequence-ii/

// class Solution {
// public:
//     int fun(int i,vector<string>&words, vector<int>&groups,int prev,int n,vector<vector<int>>&hamming,vector<vector<int>>&dp){
//         if(i==n){
//             return 0;
//         }

//     if(dp[i][prev+1]!=-1){
//         return dp[i][prev+1];
//     }

//         int notpick = fun(i+1,words,groups,prev,n,hamming,dp);
//         int pick = -1e9;

//         if(prev==-1){
//             pick = 1+fun(i+1,words,groups,i,n,hamming,dp);
//         }
//         if(prev!=-1 && groups[i]!=groups[prev] && hamming[prev][i]==1){
//             pick = 1+fun(i+1,words,groups,i,n,hamming,dp);
//         }
//         return dp[i][prev+1] = max(pick,notpick);
        
//     }

//     vector<string> getWordsInLongestSubsequence(vector<string>& words, vector<int>& groups) {
//         int n=words.size();
//         vector<vector<int>>hammingD(n,vector<int>(n,0));
//         vector<vector<int>>freq(n,vector<int>(26,0));
//         for(int i=0;i<words.size();i++){
//             for(int k=0;k<words[i].length();k++){
//                 freq[i][words[i][k] -'a']++;
//             }
//         }

//         // for(int i=0;i<n;i++){
//         //     for(int j=i+1;j<n;j++){
//         //         int count=0;
//         //         for(int k=0;k<26;k++){
//         //             if(freq[i][k]!=freq[j][k]){
//         //                 count++;
//         //             }
//         //         }
//         //         hammingD[i][j]=count;
//         //     }
//         // }
//         for(int i = 0; i < n; i++) {
//     for(int j = i + 1; j < n; j++) {

//         if(words[i].size() != words[j].size()) {
//             continue;
//         }

//         int count = 0;

//         for(int k = 0; k < words[i].size(); k++) {
//             if(words[i][k] != words[j][k]) {
//                 count++;
//             }
//         }

//         hammingD[i][j] = count;
//     }
// }

//         vector<vector<int>>dp(n+1,vector<int>(n+1,-1));

//         fun(0,words,groups,-1,n,hammingD,dp);
// vector<string>ans;
// int prev=-1;
//         for(int i=0;i<n;i++){
//             int notpick = dp[i+1][prev+1];
//             int pick = -1e9;
//             if(prev==-1){
//                 pick = 1+ dp[i+1][i+1];
//             }
//             if(prev!=-1 && groups[i]!=groups[prev] && hammingD[prev][i]==1){
//                 pick = 1 + dp[i+1][i+1];
//             }
//             if(pick>notpick){
//                 ans.push_back(words[i]);
//                 prev=i;
//             }
//         }


// for(int i=0;i<=n;i++){
//     for(int j=0;j<=n;j++){
//         cout<<dp[i][j]<< " ";
//     }
//     cout<<endl;
// }

//         return ans;
//     }
// };


class Solution {
public:

    bool valid(string &a, string &b) {

        if(a.size() != b.size()) return false;

        int count = 0;

        for(int i = 0; i < a.size(); i++) {
            if(a[i] != b[i]) {
                count++;
            }

            if(count > 1) return false;
        }

        return count == 1;
    }

    vector<string> getWordsInLongestSubsequence(
        vector<string>& words, vector<int>& groups) {

        int n = words.size();

        vector<int> dp(n, 1);
        vector<int> parent(n, -1);

        int maxi = 1;
        int last = 0;

        for(int i = 0; i < n; i++) {

            for(int j = 0; j < i; j++) {

                if(groups[i] != groups[j] &&
                   valid(words[i], words[j])) {

                    if(dp[j] + 1 > dp[i]) {

                        dp[i] = dp[j] + 1;
                        parent[i] = j;
                    }
                }
            }

            if(dp[i] > maxi) {
                maxi = dp[i];
                last = i;
            }
        }

        vector<string> ans;

        while(last != -1) {
            ans.push_back(words[last]);
            last = parent[last];
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
