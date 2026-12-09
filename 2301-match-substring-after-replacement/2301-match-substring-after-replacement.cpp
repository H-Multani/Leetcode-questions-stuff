class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {
        // constraints small enough ki mai brute force attemt kar sakta

        // toh ill check all substrings of s with same length of sub, and usme
        // dekhunga ki possible hai ya nahi value banane ka

        int m = s.size();
        int n = sub.size();

        // mapping me dekhna pad sakta hai baar baar toh unordered map ke andar
        // ek set rakh lunga

        unordered_map<char, set<char>> mpp;

        for (auto it : mappings) {
            mpp[it[0]].insert(it[1]);
        }

        // iterate thru all strings

        for (int i = 0; i <= m - n; i++) {
            // substring [i,i+n] me dhundenge ab

            // har char par jaa kar check karenge , agar same char hai ya
            // convert kar sakte then we are good, if we cant do this, check
            // next substring

            // ek boolean lelo check ye sab ke liye
            bool found = true;
            // agar substring ban gyi toh return true
            for (int j = 0; j < n; j++) {

                // toh checking current character,
                // case 1-> agar same char hai toh aage badho
                // case 2-> apan ko sub[j] wala char chahiye s[i+j] ki jagah,
                // sub wale char ko map me dhundo s[i+j] wala char bana payega
                // kya ye, agar bana payega toh aage badho, nai toh that means
                // char cannot be replaced, in this case go to next substring

                if (s[i + j] == sub[j] ||
                    mpp[sub[j]].find(s[i + j]) != mpp[sub[j]].end())
                    continue;

                // we here means string nai bani
                found = false;
                // string nai banne wali toh kyu check karu aage
                break;
            }

            if (found)
                return true;
        }

        // we here means kuch nai mila
        return false;
    }
};