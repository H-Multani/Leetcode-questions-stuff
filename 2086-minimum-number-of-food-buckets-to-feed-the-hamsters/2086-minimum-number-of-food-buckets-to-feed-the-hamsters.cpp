class Solution {
public:
    int minimumBuckets(string s) {
        // toh toh ek cheez clear hai ki -1 wala case tabhi aayega jab 3
        // hamsters line me ho, toh vo case alag bana denge apan

        int n = s.size();

        for (int i = 1; i < n - 1; i++) {
            if (s[i] == 'H' && s[i + 1] == 'H' && s[i - 1] == 'H')
                return -1;
        }

        // we here means valid hamstes bana sakte

        // ab logic ye kehta hai ki left se start karoge to hamster ke peeche
        // plate rakhne se 1 hi khayega, lekin hamster ke aage plate rakhne se 2
        // hamster kha sakte like H.H wala

        // toh apam boolean array leke chalenge and hamster ke aage plate rakh
        // denge so that aage wala kha paye, otherwise peeche plate rakh denge
        // if 2 hamsters are adjacent

        vector<bool> plate(n, false);

        for (int i = 0; i < n; i++) {
            // current banda khali hai toh aage badho
            if (s[i] == '.')
                continue;

            // we here means koi hamster baitha yaha par,

            // peeche dekho plate hai kya
            if (i > 0 && plate[i - 1]) {
                // means current hamster ke liye peeeche plate hai, jisse kha
                // sakta, move to next hamster
                continue;
            }

            // we here means peeche ya plate nai hai ya khali plate hai, check
            // aage rakh sakte h kya

            // aage rakhne ke liye waha hamster nai hona chahiye, agar aage
            // hamster hai toh waha plate nai rakh payenge apan
            if (i < n - 1 && s[i + 1] != 'H') {
                // we here means aage plate rakh sakte hai, rakh do bucket and
                // aage badho

                // aage wale me bucket rakh do and aage badho
                plate[i + 1] = true;
                continue;
            }

            // we here means aage ya hamster hai ya line khatam hai, toh aage
            // toh nai rakh payenge

            // we here means peeche possible hai plate padi ho khali wali, if
            // plate padi hai toh bhar do ek food bucket, also check if waha
            // hamster na ho, since apan hamster wali space par plate nai
            // rakhenge toh vo empty hi maanega but waha hamster hai, tph uska
            // condition alag rakhna
            if (i > 0 && !plate[i - 1] && s[i - 1] != 'H') {
                // means plate available hai, peeche wale me rakh do bucket and
                // aage badho
                plate[i - 1] = true;
                continue;
            }

            // apan yaha aayenge hi nahi since we here means na aage jagah hai,
            // na peeche jagah hai, iss case me current hamster feed not
            // possible, return -1
            return -1;
        }

        // we here means saare buckets rakh diye hai, count karlo kitne bucket
        // hai and GG
        int ans = 0;

        for (auto it : plate) {
            if (it)
                ans++;
        }

        return ans;
    }
};