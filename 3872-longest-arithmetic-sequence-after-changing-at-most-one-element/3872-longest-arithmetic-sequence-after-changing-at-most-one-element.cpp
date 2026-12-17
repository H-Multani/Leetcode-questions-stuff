class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        // normal logic se likhte
        int n=nums.size();

        // since 3 elements ko AP me laa hi sakte hai without worries
        int ans=3;

        // ek len lelo which keeps track of current subarray length
        int len=2;
        // ab ek loop me chal kar check kar maxm AP wala length kitna milra
        for(int i=2;i<n;i++){
            // common diff bw nums[i] and nums[i-1] must be same as common diff bw nums[i-1] and nums[i-2]
            if(nums[i]-nums[i-1]==nums[i-1]-nums[i-2]){
                // current element in AP, badha do len
                len++;
            }
            else{
                // we here means AP me nai hai, new subarray banega, usme bhi minm 2 eleent honge hi, reset len to 2, since 2 elements are always in AP
                len=2;
            }

            // ye toh vo jo normally ban rhe, inme 1 element change karke ans ka len can be increased by 1 hence len+1 kiya
            ans=max(ans,min(n,len+1));
        }


        // ab loop chaka kar chk karo if we can merge 2 subarrays
        for(int i=1;i+1<n;i++){
            // ek AP ends at i-1 and another AP starts at i+1
            // i+1 and i-1 me gap kitna hai
            int gap=nums[i+1]-nums[i-1];

            // agar gap is odd means current banda beech me toot hi nai sakta in such case yaha merge nai kar sakte aage bahdo
            if(gap%2!=0) continue;

            // common diff to join left and rt AP is
            int d=gap/2;

            // ab agar nums[i] and nums[i-1] me already itna common diff hai then why check here, this is already in AP, badho aage
            if(nums[i]-nums[i-1]==d) continue;


            int left=1;
            // ab left me check karo ki ye common difference d wale kitne elements hai AP me
            for(int j=i-1;j>=1 && nums[j]-nums[j-1]==d;j--){
                // means current element is in AP
                // badha do left ka cnt
                left++;
            }

            // same cheez with rt
            int rt=1;
            // ab left me check karo ki ye common difference d wale kitne elements hai AP me
            for(int j=i+1;j+1<n && nums[j+1]-nums[j]==d;j++){
                // means current element is in AP
                // badha do rt ka cnt
                rt++;
            }

            // now best ans will be left wale AP ka length+rt wale AP ka length +current element(1)
            ans=max(ans,left+rt+1);
        }

        return ans;
    }
};