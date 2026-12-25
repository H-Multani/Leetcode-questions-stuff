class Solution {
public:
    int flipLights(int n, int presses) {
        // since 3 bulb ka pattern sabme repeat karega toh chahe 3 bulb ho chahe
        // 1000 ho ans same hi aayega, toh update n
        n = min(n, 3);

        // if press hi nai h to
        if (presses == 0) {
            // no changes can be done, only 1 state possible
            return 1;
        }

        // agar 1 press hoga toh
        if (presses == 1) {
            // yaha cases ban sakte for n=1,2,3
            // for n=1, we have 2 states which can be made, true or false
            // for n=2, we have 3 states which can be made,
            // for n=3, we have 4 states which can be made,  bana do
            if (n == 1)
                return 2;
            if (n == 2)
                return 3;
            if (n == 3)
                return 4;
        }
        // agar 2 press hoga toh
        if (presses == 2) {
            // yaha cases ban sakte for n=1,2,3
            // for n=1, we have 2 states which can be made, true or false
            // for n=2, we have 4 states which can be made,
            // for n=3, we have 7 states which can be made,  bana do
            if (n == 1)
                return 2;
            if (n == 2)
                return 4;
            if (n == 3)
                return 7;
        }

        // we here means we have >=3 presses, iss case me we have
        // for n=1, we have 2 states which can be made, true or false
        // for n=2, we have 4 states which can be made,
        // for n=3, we have 8 states which can be made,  bana do
        if (n == 1)
            return 2;
        if (n == 2)
            return 4;
        
        // we here means n>=3 hai and presses bhi >=3 hai, toh saare 3 bulb ke combinations bana sakte hai apan which will spread to all remaining 1000+ bulbs, 3 bulb ke saare combinations are 8 combinations bhej do
        if (n == 3)
            return 8;


        // ye dummy ke liye likha hai ye kabhi nai hone wala
        return 0;
    }
};