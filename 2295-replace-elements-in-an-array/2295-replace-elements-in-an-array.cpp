class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        // sab values ke index store karlo map me with values
        unordered_map<int,int> mpp;
        int n=nums.size();

        for(int i=0;i<n;i++){
            // current bande ka index store karlo map me 
            mpp[nums[i]]=i;
        }

        // ab jo operations hai simulate karlo bass
        for(auto it:operations){
            // replace element it[0] with it[1]
            int x=it[0];
            int y=it[1];

            // x jo bhi idx par hai nikal lo
            int idx=mpp[x];

            // iss idx par original array me y daal do
            nums[idx]=y;

            // map me bhi idx ka element update karlo

            // new element ka idx daal do bass, purana alag karne ka no need, purana ka erase will take time, just overrite the existing value
            mpp[y]=idx;
        }

        // GG kaam khatam
        return nums;

    }
};