
class Solution {
public:

    vector<int> topoSort(
        unordered_map<int, vector<int>>& adj,
        vector<int>& indegree,
        int totalNodes
    ) {
        queue<int> q;

        for(int i = 0; i < totalNodes; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> res;

        while(!q.empty()) {
            int u = q.front();
            q.pop();

            res.push_back(u);

            for(int v : adj[u]) {
                indegree[v]--;

                if(indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if(res.size() != totalNodes) {
            return {};
        }

        return res;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Assign a unique group to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        unordered_map<int, vector<int>> itemGraph;
        vector<int> itemIndegree(n, 0);

        unordered_map<int, vector<int>> groupGraph;
        vector<int> groupIndegree(m, 0);

        // Build both graphs
        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                // Item dependency
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if(group[i] != group[prev]) {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree, n);

        if(itemOrder.size() != n) {
            return {};
        }

        // Topological sort of groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, m);

        if(groupOrder.size() != m) {
            return {};
        }

        // Store sorted items group-wise
        unordered_map<int, vector<int>> groupToItems;

        for(int item : itemOrder) {
            groupToItems[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> ans;

        for(int g : groupOrder) {
            for(int item : groupToItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
