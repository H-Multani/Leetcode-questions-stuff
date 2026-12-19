class Solution {
public:
typedef long long ll;
int n;
    ll memo[1001];

    ll solve(int l,int k,vector<ll>& pre, vector<ll>& precost){
        // base case
        if(l==n){
            // out of bound h apan, return 0
            return 0;
        }

        // memo me hai toh yehi se bhejdo
        if(memo[l]!=-1) return memo[l];

        // best ans start me INT_MAX rakhlo
        ll ans=LLONG_MAX;

        // ab yaha apan DP lagayenge
        // current subarray starts frm l, can go to any r

        // prerequisite nikal lenge yehi par since kaam aayega

        // [0,..l-1] tak ka cost nikal lo
        ll costBreforeStart= (l>0)? precost[l-1]:0;

        // remaining cost ka sum kya ho jayega, ie [l,..n-1] tak ka
        ll remainingCostSum=precost[n-1]-costBreforeStart;



        // toh saare subarray ke possibilites dekh lo badhiya
        for(int r=l;r<n;r++){

            // current subarray ka costsum will be
            ll costsum=precost[r]-costBreforeStart;
            // ye [l,...,r] tak ka cost sum de dega


            // current subarray= X+Y;

            // curr subarray ka cost nikalo
            // X=pre[r]*costsum
            // y=k*remainingCostSum
            ll currSubArrCost=(pre[r]*costsum) +(k*remainingCostSum);

            // ab ans update kardo, current subarray ka cost nikal liye apan, aage r+1 wale idx se explore karenge apan
            ans=min(ans,currSubArrCost+solve(r+1,k,pre,precost));
        }

        return memo[l]=ans;

    }
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n=nums.size();

        // 2 prefix sums banenge ek cost store karega baaki nums ka sums
        vector<ll> pre(n);
        vector<ll> precost(n);

        pre[0]=nums[0];
        precost[0]=cost[0];

        // bhar do
        for(int i=1;i<n;i++){
            pre[i]=pre[i-1]+nums[i];
            precost[i]=precost[i-1]+cost[i];
        }

        // memoize kardo, 1 thing changes only which is l
        memset(memo,-1,sizeof(memo));

        // explore kardo DP se
        return solve(0,k,pre,precost);
        // we send idx 0, and fir k,pre,precost are constant wala item

    }
};