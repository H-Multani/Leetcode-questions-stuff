class Solution {
public:
    int memo[1<<22];

    int solve(int mask,int n,vector<int>& indegree,unordered_map<int,vector<int>> &adj, vector<int>& score){
        // base case, mask ka saara bit set ho gaya toh 2^n -1 value banega, iss case me no more areas to explore return krdo, 2^n can be made by left shift 1 by n time
        if(mask==(1<<n)-1){
            return 0;
        }

        // memo me hai wahi se bhejdo
        if(memo[mask]!=-1) return memo[mask];

        // current banda jo lenge uska posn kya banega, decided by kitne le chuke abhi already, which is no of set bits, since no of set bits denote ki kitne elements visited already, toh posn mil jayega, and current new node ka score nikalenge toh purane node ka cnt+1 karenge
        int pos=__builtin_popcount(mask)+1;

        int ans=0;

        // ab har bit par jaa kar dekho le sakte kya, uski condition rahegi
        for(int i=0;i<n;i++){
            // ith node visited hai toh aage badho, i th node is mask me ith bit, which is checked by mask&(1<<i), 1<<i se i th bit will become 1 baaki 0, fir AND karne se agar mask me vo bit set hai toh non 0 ans aayega, otherwise 0 aayega GG
            if(mask&(1<<i)){
                // we here means bit is already set, no need to explore here
                continue;
            }

            // we here means bit is not explored, ab indegree dekho, agar indegree is 0 tabhi explore karna 

            if(indegree[i]!=0){
                continue;
            }

            // we here means indegree is 0, can explore

            // lekin visit krne se pehle children ka indegree -1 kar dena
            for(auto child:adj[i]){
                indegree[child]--;
            }

            // current node ka overall score will be score[node]*pos, isme pos upar nikal chuke apan already, update and explore

            // also aage wale bande me current node is visited, toh current i th bit ko set kar denge aage wale mask ke liye , bit set karne ke liye we do mask|(1<<i)
            ans=max(ans,(score[i]*pos+ solve(mask|(1<<i),n,indegree,adj,score)));

            // ab explore kar liye hai toh indegree vpaas undo kardo , since boht paths possible hai topo sort ke , like shown above, toh unke paas indegree honi chahiye
            for(auto child:adj[i]){
                indegree[child]++;
            }
        }

        // ab ans bana liye honge apan, bhej do
        return memo[mask]=ans;



    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // ok toh we will use topo sort wala algo but with some changes, topo
        // sort me indegree lagta hai, and uske hisab se traverse karte apan,
        // yaha we need ki score maxm aaye, toh same indegree wale bande aage
        // peeche jaa kar score badha ya kam kar sakte hai, isko explore karna
        // padega har case ke liye

        // also maan lo nodes 2,3,4 ka indegree is 0, toh we can go 2->3->4 ,
        // 2->4->3 , 3->2->4 , etc.., har case me alag score banega since
        // elements aage peeche honge, toh recursion se explore karenge isko,
        // lekin we will need to keep track ki konsa element use hua hai,
        // visited array le sakte hai but usme dikkat ye hogi ki since node
        // exploration ke paths hai, har path ke liye alag visited array lagega,
        // toh memoize nai kar payenge, since apan node thodi bhejenge recursion
        // me

        // keep in mind, apan node ke children nai explore karre hai ki current
        // node ke children par jao, apan pura tree explore karre hai, jaha
        // indegree 0 milegi wahi chale jayenge, which makes harder since ab koi
        // parent child wala scene nai hai, same nodes will be revisited in
        // different order, like 2 ke baad 3, 3 ke baad 4 etc, toh we cant
        // memoize for a node, since current node can be at posn 3,9,0 whatever,
        // kaise memo lagaoge isme, posn 3 ke liye ho sakta multiple paths ho
        // neeche side for other nodes(higher indegree wale),

        // apan seedha visited array bhejenge, and end me uss visited nodes ke
        // order ke liye score jo nikla hai vahi memoize karenge apan , lekin
        // pure vis array ko store karna padega iske liye which is not ideal,
        // since memo me variable store karte apan usually not full array, toh
        // here we will use bit mask,

        // mask is basically a variable jisme n bits honge, and current bit is
        // set means current element visited hai already, aage dekhenge isme hi,
        // yaha we dont even need to keep track of positions, since if 4 bits
        // are set means 4 elements visited, toh current bande ka 5 th bit hoga
        // toh 5th posn hoga uska


        // adj list and indegree bana lo
        unordered_map<int,vector<int>> adj;
        vector<int> indegree(n,0);

        // bhar do 
        for(auto it:edges){
            int u=it[0],v=it[1];

            adj[u].push_back(v);
            // indegree v ka badhega since u to v edge gaya h
            indegree[v]++;
        }

        // memoize krne ke liye, 1 thing changes which is mask, mask me n bits hai, toh that means 2^n jitne values aa sakte, n=22 max, toh bana do
        memset(memo,-1,sizeof(memo));

        // initially no node visited toh mask will have no set bits, toh value will be 0, uske alava n, indegree,score,adj bhejo as usual
        return solve(0,n,indegree,adj,score);
    }
};