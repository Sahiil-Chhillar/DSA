class Solution {
public:
    map<pair<int, vector<int>>, int> dp;
    int dfs(int pos,int& n,vector<vector<int>>& adj,vector<int> indegree,vector<int>& score,int mask){
        if (dp.count({mask, indegree})) {
            return dp[{mask, indegree}];
        }
        int ans=0;
        for(int i=0;i<n;i++){
            if(indegree[i]==0 && !(mask&(1<<i))){
                vector<int> temp=indegree;
                for(auto it:adj[i]){
                    temp[it]--;
                }
                int newmask=mask|(1<<i);
                ans=max(ans,pos*score[i]+dfs(pos+1,n,adj,temp,score,newmask));
            }
        }

        return dp[{mask,indegree}]=ans;
    }

    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<vector<int>> adj(n);
        vector<int> indegree(n);
        
        if(edges.size()==0){
            int ans=0;
            int pos=1;
            sort(score.begin(),score.end());
            for(auto i:score){
                ans+=(pos*i);
                pos++;
            }
            return ans;
        }

        for(auto it:edges){
            int u=it[0];
            int v=it[1];
            adj[u].push_back(v);
            indegree[v]++;
        }

        return dfs(1,n,adj,indegree,score,0);
    }
};