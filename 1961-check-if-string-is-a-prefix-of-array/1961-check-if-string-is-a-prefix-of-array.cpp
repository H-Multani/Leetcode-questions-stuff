class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        // bana do
        string pre="";

        for(auto it:words){
            pre+=it;
        if(pre==s) return true;
        }

        return false;
    }
};