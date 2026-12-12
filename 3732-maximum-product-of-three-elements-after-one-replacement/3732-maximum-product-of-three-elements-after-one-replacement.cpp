class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        // ok toh simple logic hai essentially, biggest 2 ka product nikal lo,
        // then 3rd wala 10^5 ya -10^5 rakh dena mast easy

        // toh sort kardo pehle toh so that order me aa jaaye elements
        sort(nums.begin(), nums.end());

        // ab biggest 2 elements ka product can be in 3 ways,
        // way 1-> nums[0]*nums[1];
        // when 2 most -ve elements make +ve element, like (-5)*(-10)-> +50

        // way 2-> nums[n-1]*nums[n-2];
        // when 2 most +ve elements make +ve element biggest, like (5)*(10)->
        // +50

        // way 3-> nums[0]*nums[n-1];
        // when 1 most +ve and -ve elements make bigg -ve element biggest, like
        // (-5)*(10)-> -50, useful since numerically bigg

        // apna kaam biggest numeric value se hai , uske sign se nai hai apna
        // kaam kuchh

        // since bigg number ke sath - hoga toh third value will be -10^5 and
        // bigg number ke sath + hoga toh third value will be +10^5

        // toh jo bhi maxm ans hai nikal lo pehle toh
        int n = nums.size();
        long long ans =
            max({abs(1LL*nums[n - 1] * nums[n - 2]), abs(1LL*nums[0] * nums[1]),abs(1LL*nums[0]*nums[n-1])});

        // ab jo bhi aaya ye +Ve hi hoga,since - wale ko +Ve bna diya abs se, ab
        // third element will be 10^5 +ve wala, multiply and return GG
        return ans * 100000;
    }
};