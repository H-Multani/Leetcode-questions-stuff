class Solution {
public:
    typedef long long ll;
    long long appealSum(string s) {
        int n=s.size();

        // we will need ki current char pehle kaha mila hai store that
        vector<int>last(26,-1);

        ll ans=0;

        // yaha logic use karre hai ki current character kitne substring me uniqie hai

        // like maan lo char c in string s is like [.....c....] maan lo c ke pehle 5 char hai and c ke baad 6 char hai like [wueggchfieug], yaha c='c' hi hai, so its like [wuegg c hfieug]

        // yaha count karo ki current character c is uniqie in how many substrings, these are the substrings

        // wueggc, ueggc, eggc, ggc, gc,c-> 6 substrings here AND
        // chfieug,chfieu,chfie,chfi,chf,ch-> 6 substrings here AND
        // fir inn 6*6 ke saare combinations= 36 total
        // notice that upar wali 6 are made by keeping ending char as current character and neeche wali 6 are made by keeping current char as starting char

        // dono ko multiply kardo toh we got 36 combinations, ie itne substrings me current char c is unique 

        // toh formula banega for current character, at idx i

        // idx i wale char se pehle i+1 characters hai, and current idx i ke aage we have n-i no of characters, jinke substrings banenge and combinations banenge

        // toh overall (i+1)*(n-i) combinations where current char is uniqie

        // lekin isme dikkat h, maan lo string like [wuceggchf]-> [wu c egg c hf]

        // ab same char is 2 times ab kaise change hoga, 

        // idx 2 wala c is common in substrings
        // wuc,uc,c -> 3 on left side
        // ceggchf,ceggch,ceggc,cegg,ceg,ce -> 6 on rt side

        // fir inka combinations which is 3*6=18 combinations

        // idx 6 wala c is common in substrings
        // wuceggc,uceggc,ceggc,eggc,ggc,gc,c, -> 7 on left side
        // chf,ch -> 2 on rt side
        // total combinations which is 7*2=14

        // lekin yaha dhyan se dekho kuch substrings are too common like 
        // wuceggchf-> counted 2 times
        // uceggchf-> counted 2 times
        // ceggchf-> counted 2 times
        // ceggch-> counted 2 times
        // ceggc-> counted 2 times
        // and more
        // fir inka combinations which is 3*6=18 combinations

        // toh matlab direct nai laga sakte formula, lekin dekho ek cheez, current idx 6 wale c ke liye idx 2 wale c ke aage wale hi unique hai

        // ie idx 6 wale c ke liye saare substrings which are after idx 2 are uniqie, since pichla wala c idx 2 par chhoot gaya toh uss c ke sath usse banne wale substrings bhi chhot gaye, which is what we need so that we dont count 2 times

        // toh apan counting bass current idx 6 se idx 2 tak kaenge, uske aage sab uniqie milega apan ko

        // toh for idx 6 we will count from idx 2 ke baad se, toh string will be [eggchf]

        // iske liye substrings will be 
        // eggc,ggc,gc,c-> 4 uniqie on left side
        //  chf,ch -> 2 on rt side

        // total uniqie substring combinations-> 4*2=8 which is correct

        // yehi logic laga lenge for that , idx 6 ke liye counting apan 2 ke baad start kiya ie [6-2]= 4 char to play with

        // toh formula me bass ek change hoga, insted of (i+1)*(n-i) we will do (i-last[c])*(n-i)

        // bass ye peehce side karne se aage wala apne aap sahi baith jayega, nai toh both left and rt side se last wala char nikalte and then dekhte but not needed here

        // har char ke liye substrings count kar lenge and return ans
        for(int i=0;i<n;i++){
            int ch=s[i]-'a';

            // left me kaha se start karna hai-> we start from jaha last time same char mila tha apan ko, uske aage se
            int leftst=i-last[ch];
            // rt end nikalo
            int rtend=n-i;

            // ans me daal do product karke

            // overall formula we use here is 
            // (i-last[c])*(n-i)
            ans+=1LL*leftst*rtend;

            // aage wale char ke liye current char will be last, update i
            last[ch]=i;

        }

        return ans;


    }
};