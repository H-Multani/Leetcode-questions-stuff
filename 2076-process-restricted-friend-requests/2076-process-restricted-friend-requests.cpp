#define vi vector<int>
class DSU {
    vi parent, sizee;

public:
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
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        // kaafi simple hai ye toh, DSU use kar lenge 1 DSU me hi jayega

        // sabse pehle we will iterate through all restrictions and unko DSU me
        // laga denge , so that agar 2 nodes ka super parent same hai toh they
        // cant be friends

        // fir apan requests pr iterate karenge aage, agar dono nodes ke super
        // parents are same, means these cant be connected, since are already
        // friends hai indirect friends, iss case me ans me true bhej denge

        // ab aayga second case, jab dono ke super parents are not same, ab apan
        // restrictions me iterate karenge, restrictions ke super parents nikal
        // kar compare karenge, agar similar mila means cannot be connected, in
        // such case send false

        // it will make sense trustt

        // n nodes ka dsu bano pehle toh
        DSU* dsu = new DSU(n);

        // ab ans banaenge direct
        vector<bool> ans;

        // iterate thru the requests
        for (auto req : requests) {
            // u ko v se connect krna hai
            int u = req[0], v = req[1];

            // dono ke super parent nikalo
            int sup_u = dsu->parentt(u);
            int sup_v = dsu->parentt(v);

            // agar dono ke super parents same hue toh
            if (sup_u == sup_v) {
                // means dono indirectly friends hai already, true bhej do and
                // aage badhao
                ans.push_back(true);
                continue;
            }

            // we here means dono ke super parents same nai hai, ab restrictions
            // me dhundo ki kuch milra kya

            bool found = true;

            for (auto it : restrictions) {
                // m and n cannot be friends chahe direct ya indirect
                int m = it[0], n = it[1];
                // dono ke super parent nikalo
                int sup_m = dsu->parentt(m);
                int sup_n = dsu->parentt(n);

                // ab check karna hai apan ko
                // agar m and n ka super parent pair similar to u and v ka super
                // parent pair meaning these cant be friends, since matha lagao,
                // u ka super parent sup_u, and v ka super parent sup_v, toh
                // apan ghum fir kar [sup_u,sup_v] wala pair banane jaa rhe hai
                // yaha parr

                // toh agar ye pair restricted me hai toh nai bana payenge apan
                // since dusre nodes clash honge, like suppose nodes 1 and 3
                // cannot be friends, 1 ka super parent is 0, 3 ka super parent
                // is 2, toh meaning [0,2] cant be friends either(since 0 ka
                // child is 1 and 2 ka child is 3 so indirect friend ban jayenge
                // which is not needed )

                // ab maan lo aage chal kar we have node 6 and 8 for friend
                // requests, 6 ka super parent is 0 and 8 ka super parent is 2,
                // meaning [0,2] wala friendship banane ka baat chalra, toh ye
                // nai kar payenge since 1 and 3 wala clash karega yaha yehi
                // logic hai

                // basically apan [6,8] ko friends nai bana sakte bcoz 6 ka
                // super parent is 0 and 8 ka super parent is 2, toh basically
                // [0,2] ka friends banega, lekin 0 ka child 1 and 2 ka child 3
                // cannot be friends, toh that means [0,2] cannot be friends
                // either

                // toh overall [6,8] ki friendship rok raha hai [1,3] wala since
                // dono ke super parents same hai toh indirect friend request
                // banegi yehi scene , both have super parent pair [0,2] yehi
                // scene hai

                // toh here [sup_m,sup_n] cant be friends, to we will check this
                // with the request [sup_u,sup_v], agar same group mila means
                // these cant be friends, in which case send false

                if ((sup_u == sup_m && sup_v == sup_n) ||
                    (sup_u == sup_n && sup_v == sup_m)) {
                    // we here means restricted pair ka friends banana chah rhe
                    // apan , nai ban payega, send false ans and aage badho
                    ans.push_back(false);

                    // found ko false mark kardo, since current wala is
                    // restricted
                    found = false;

                    // yehi se false aa gaya friend request ka why even check
                    // other restrictions
                    break;
                }
            }
            if (found) {
                // we here means found=true, means koi bhi restriction nai mila
                // apan ko means u and v can be friends,iss case me u and v join
                // kardo
                dsu->unionSets(u, v);

                // and since these can be friends means ans me true bhej do
                ans.push_back(true);
            }
        }

        return ans;
    }
};