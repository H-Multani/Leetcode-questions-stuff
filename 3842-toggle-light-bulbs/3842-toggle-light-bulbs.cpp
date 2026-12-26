class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> ans;
        vector<int> bulb(101,0);

        for(auto it:bulbs){
            bulb[it]=bulb[it]^1;
        }

        // now terate thru and make ans
        for(int i=0;i<101;i++){
            if(bulb[i]){
                ans.push_back(i);
            }
        }

        return ans;
    }
};