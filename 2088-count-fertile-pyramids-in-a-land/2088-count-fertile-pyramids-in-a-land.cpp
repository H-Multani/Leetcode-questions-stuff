class Solution {
public:
    // funcn me grid ka copy bhejna, since update karenge isko apan, and aage
    // reverse krna hai grid ko toh baad ke liye og grid rehna chahiye
    int cntgrid(vector<vector<int>> grid) {
        // ab grid me inverted cnt kar lenge

        // also counts save krne ke liye apan new grid bhi le sakte hai DP wala,
        // lekin mai current wale me hi kar dunga update,

        // only change here will be ki agar value ab non 0 hai toh fertile hai,
        // otherwise 0 hai toh infertile

        int rows = grid.size();
        int cols = grid[0].size();

        // lage haath ans bana lenge, count kar lenge kitne pyramids banre
        int ans = 0;

        // ab loop chala denge
        for (int i = 1; i < rows; i++) {
            for (int j = 1; j < cols - 1; j++) {
                // the reason we started from row 1 is bcoz hum hamesha [i][j]
                // wali row ko apex maan kar i-1 th row me dekhenge, similarly
                // the reaseon we started from 1st col and cols-1 tak jaa rhe is
                // bcoz hum current [i][j] ke apex se [i-1][j-1] and [i-1][j+1]
                // access karenge

                // current bande ko apex maan kar peeche dekho pyramid ban rha
                // kya peeche bande par pyramdid ke liye 2 conditions hai
                // necessary, current banda should be fertile and current ke
                // peeche wala [i-1][j] wala should be fertile as well
                if (grid[i][j] && grid[i - 1][j]) {
                    // we here means dono fertile hai, ab peeche wali row me
                    // dekho ki kitne depth ka pyramid bana sakte waha se

                    // apan grid me hi update kar denge, toh grid[i][j] will
                    // store ki current banda kitne depth ka pyramid bana sakta,

                    // toh if [i-1][j-1] can make pyramid of depth 4 and
                    // [i-1][j+1] can make pyramid of depth 7, then apan
                    // min(4,7)=4 size ka pyramid bana sakte keeping current
                    // banda as apex, wahi logic lagayenge, this minm is bcoz ek
                    // side me 4 depth tak ka fertile hai and ek side me 7 depth
                    // ka fertile hai, toh current se apan pyramid 4 depth ka
                    // fertile hi bana payenge since we will be limited by
                    // chhoti side ka fertile land

                    // toh agar [i-1][j-1] and [i-1][j+1] se overall 4 depth ka
                    // pyramid mil raha hai toh current bande ko include
                    // karke(ie current bande ko apex leke pyramid banaenge toh)
                    // dekhenge toh 4+1=5 depth ka pyramid milega apan ko yehi
                    // logic laga kar grid me update kar denge

                    // overall [i][j] par biggest pyramid will be of depth
                    // min([i-1][j-1],[i-1][j+1])+1, kardo update
                    grid[i][j] =
                        min(grid[i - 1][j - 1], grid[i - 1][j + 1]) + 1;

                    // ab counting ke liye thoda dimaag lagana

                    // 5 depth ka pyramid will contain smaller pyramid of size
                    // 4,3,2 as well ie 111111111
                    //  1111111
                    //   11111
                    //    111
                    //     1

                    // ye 5 depth ka pyramid, this contains total 4 pyramids of
                    // depths 2,3,4,5 aurr bhi hai lekin current apex se start
                    // hone wale 4 hi hai wahi count karenge bass

                    // baaki wale pyramids apne respective apex par apne aap
                    // count ho jayega

                    // toh grid[i][j] depth ka pyramid will make total
                    // grid[i][j]-1 jitne pyramids, NOTE-> these pyramids have
                    // common apex which is [i][j] wala, karlo ans me count
                    ans += grid[i][j] - 1;
                }
            }
        }

        return ans;
    }

    int countPyramids(vector<vector<int>>& grid) {
        // funcn bana lenge reverse grid count karne ke liye

        int ans = cntgrid(grid);

        // ab reverse wale triangles count kar liye hai apan ne, ab normal
        // triangles cnt krne ke liye , grid ko hi reverse kardo and once again
        // reverse find wala funcn chala do its the same thing

        reverse(grid.begin(), grid.end());

        ans += cntgrid(grid);

        return ans;
    }
};