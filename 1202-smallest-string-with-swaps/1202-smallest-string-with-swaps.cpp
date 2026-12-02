#define vi vector<int>
class DSU {

public:
    vi parent, sizee;
    int components;
    vector<int> ans;
    DSU(int nodes) {
        // jitne nodes hai utne parent ke locations banao
        parent.resize(nodes);
        // jitne nodes hai utne parent ke locations banao, and since initialyy
        // all nodes are unconnected, hence sabka size 1 hai
        sizee.resize(nodes, 1);

        // iota funcn basically 0 se chalu karke increasing values bhar raha hai
        // parent array me its the exact same thing as int curr=0; for(int
        // i=0;i<parent.size();i++){
        //     parent[i]=curr;
        //     curr++;
        // }
        // basically makes parent array like {0,1,2,3,4,5,6....}
        // we do this since originally, saare nodes khud ke parent hai, ie 1 is
        // parent of itself,2 is parent of itself....
        iota(parent.begin(), parent.end(), 0);

        // since intially there are no edges, all nodes are separate components,
        // jaise jaise add karte jaenge edges ko components kam hote
        // jaenge(since joined edges will be in common graph)
        components = nodes;
        ans.clear();
    }

    // finds super parent of current node u
    int parentt(int u) {
        // if u ka parent u khud hai, means we have reached super parent, return
        // u(since its the super parent)
        if (parent[u] == u)
            return u;

        // find u ke parent ka parent
        // parent[u]=> u ka parent
        // parentt(parent[u])=> (u ka parent) ka parent
        // set parent[u] to u ke parent ka parent
        // and return parent[u]
        // logic of how this is useful in nb
        return parent[u] = parentt(parent[u]);
    }

    // joins node u and v
    void unionSets(int u, int v) {
        int super_parent_of_u = parentt(u), super_parent_of_v = parentt(v);
        if (super_parent_of_u == super_parent_of_v)
            return;
        if (sizee[super_parent_of_u] < sizee[super_parent_of_v])
            swap(super_parent_of_u, super_parent_of_v);

        parent[super_parent_of_v] = super_parent_of_u;
        sizee[super_parent_of_u] += sizee[super_parent_of_v];

        components--;
    }

    void update() {
        for (int i = 0; i < parent.size(); i++) {
            parentt(i);
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        // ok toh ek cheez kar sakte hai ki DSU use kar sakte yaha

        // saare elements which can be swapped ko join kardo like [0,3],[3,7] ke
        // liye node 0,3,7 will have common parent since inn idx wale bande can
        // be swapped to be anywhere among themselves, like idx 0 wala char can
        // go to idx 3,7 via swapping and stuff.

        // aise karke saare componenets bana lenge, then har component ke idx
        // par jaa kar characters nikal lenge, sort the characters, place in
        // original place and GG

        // basically if pairs like [0,3],[3,7] then 0,3,7 have characters which
        // can be swapped among  each other ie idx 0 wala char can go to idx 3,7
        // and vice versa.

        // toh apan inn idx 0,3,7 par normal logic se sorting kar
        // sakte hai since we need lexico smallest order.

        // toh apan DSU se sabke parent common kar denge and then idx 0,3,7 wale
        // char nikal lenge,

        // sort kar denge (since ye idx wale char can swap to any place among
        // themselves, which is basically sorting ka logic lekin on select idx
        // characters only ),

        // then new characters ko original idx 0,3,7 ki place
        // par rakh denge , this way current component ke liye lexico smallest
        // order mil gaya

        // do this for all components

        // isse saare components ke characters apne hisab se lexico smallest
        // order me rahenge, which is what we needed, and all update the og
        // string s, toh end me wahi return kar denge

        int n = s.size();

        // DSU bana lo
        DSU* dsu = new DSU(n);

        // ab pairs par iterate karlo and DSU me join kardo pairs ko
        for (auto it : pairs) {
            dsu->unionSets(it[0], it[1]);
        }

        // ek bari DSU update kardo, so that parent array is updated with latest
        // indexes
        dsu->update();

        // ab DSU par chalenge apan , common parents wale saare nikal lenge save
        // in a mapp

        // common parent wale saare idx nikal lo
        unordered_map<int, vector<int>> mpp;
        for (int i = 0; i < n; i++) {

            // current idx i wale character ka parent is dus->parent[i] map me
            // daal do
            mpp[dsu->parent[i]].push_back(i);
        }

        // ab iterate over the map and ans banayenge apan
        for (auto it : mpp) {
            // current parent ke idx which can swap within themselves are
            // it.second

            // it.second wale idx ke characters nikal lo string bana lo abhi ke
            // liye
            string curr = "";
            for (auto it2 : it.second) {
                curr += s[it2];
            }

            // ye wale saare characters can swap within themselves any time they
            // want and we need lexicographic smallest string , toh lexico
            // smallest order me jama do, sort the curr stirng to that saare
            // characters correct posn par aa jaaye
            sort(curr.begin(), curr.end());

            // ab we have characters ka correct order, lekin isko correct idx me
            // original string me bhi daalna padega

            // curr par iterate ke liye idx lagega
            int i = 0;

            // ab iterate through the indexes again lekin this time update in
            // original string s
            for (auto it2 : it.second) {

                // s[it2] wala char ki jagah new character aayega ab curr[i], this is lexico smallest order 
                s[it2] = curr[i];

                // current character sahi place par place kar diye hai apan idx aage badhao 
                i++;
            }
            // ab original string me update kar diya, saare characters are at
            // the best lexico smallest posn they can get to by swapping among
            // each other
        }

        // we here means sab update ho chuka hoga originals string me return s
        return s;
    }
};