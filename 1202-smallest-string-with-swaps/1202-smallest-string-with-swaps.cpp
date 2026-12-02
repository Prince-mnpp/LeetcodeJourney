class DSU{
    vector<int> parent;
    vector<int> rank;
    public: 
        DSU(int n){
            parent.resize(n);
            rank.resize(n);

            for(int i=0; i<n; i++){
                parent[i] = i;
                rank[i] = 0;
            }
        }
        int find(int x){
            if(parent[x] == x) return x;

            return parent[x] = find(parent[x]);
        }

        void unite(int x, int y){
            int u = find(x);
            int v = find(y);

            if(u == v) return;

            if(rank[u] > rank[v]){
                parent[v] = u;
                rank[u] += rank[v];
            }
            else if(rank[u] < rank[v]){
                parent[u] = v;
                rank[v] += rank[u];
            }
            else{
                rank[u]++;
                parent[v] = u;
            }

        }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU d(n);

        for(auto &pair : pairs){
            d.unite(pair[0], pair[1]);
        }
        vector<int> root(n);
        vector<string> letters(n);

        for(int i=0; i<n; i++){
            letters[root[i] = d.find(i)] += s[i];
        }
        for(auto &chars : letters){
            ranges::sort(chars, greater{});
        }

        for(int i=0; i<n; i++){
            s[i] = letters[root[i]].back();
            letters[root[i]].pop_back();
        }
        return s;
    }
};