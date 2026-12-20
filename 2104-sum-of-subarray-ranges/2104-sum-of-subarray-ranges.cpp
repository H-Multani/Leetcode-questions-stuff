class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        // brute force it the constraints are too smoll

        long long ans=0;
        int n=nums.size();
        for(int i=0;i<n;i++){
            // current subarray ka largest and smallest element ke liye variable lelo
            int big=nums[i],smol=nums[i];
            for(int j=i;j<n;j++){
                // current subarray is from [i,j]

                // update big and smol
                big=max(big,nums[j]);
                smol=min(smol,nums[j]);


                // ab big and smol are biggest and smallest element in current subarray , diff nikal kar ans me daal do
                ans+=(big-smol);
            }
        }

        return ans;
    }
};