class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        // ab banante hai optimal solution, biggest 2 numerical value chahiye apan ko, since bigg 2 ka product kar lenge and third will be 10^5

        // looping karke biggest value nikal sakte O(n) me apan, nikal lenge

        int big1=INT_MIN,big2=INT_MIN;

        // biggest 2 values nikalne ka logic tha apan ke paas O(n) wala 

        for(auto it:nums){
            int val=abs(it);

            if(val>big1){
                big2=big1;
                big1=val;
            }
            else if (val>big2){
                big2=val;
            }
        }

        // ab 2 biggest values nikal gyi hai, ans will be big1*big2*100000 

        return 1LL*big1*big2*100000;


    }
};