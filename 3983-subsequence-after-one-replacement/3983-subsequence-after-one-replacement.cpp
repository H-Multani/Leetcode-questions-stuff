class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n=s.size();

        int m=t.size();

        vector<int> leftfirstfree(n,100001);
        int j=0;
        // bhar do left wale array ko
        for(int i=0;i<n;i++){
            // character match nai karra toh aage badhao
            while(j<m && t[j]!=s[i]){
                j++;
            }

            // j==m hua toh means array traverse kar liye apan, break frm 
            if(j==m) break;

            // we here means t ka j th char same as s ka i th char, update kardo next usable index array me
            leftfirstfree[i]=j+1;

            // move to next index
            j++;
        }

        vector<int> rtfirstfree(n,-1);
        j=m-1;
        // bhar do left wale array ko
        for(int i=n-1;i>=0;i--){
            // character match nai karra toh aage badhao
            while(j>=0 && t[j]!=s[i]){
                j--;
            }

            // j==m hua toh means array traverse kar liye apan, break frm 
            if(j<0) break;

            // we here means t ka j th char same as s ka i th char, update kardo next usable index array me
            rtfirstfree[i]=j-1;

            // move to next index
            j--;
        }


        // ab ans dhundo, check if current character can be replaced

        for(int i=0;i<n;i++){
            // current bande ko replace karna hai, left me first free idx dhundo
            int leftfree=(i-1>=0)?leftfirstfree[i-1]: 0;
            
            // current bande ko replace karna hai, rt me first free idx dhundo
            int rtfree=(i+1<n)?rtfirstfree[i+1]: m-1;

            // ab range hai [leftfree,rtfree] tak ki, ye range hai for current character, ie current character ko replace karne ke liye iss range me se koi bhi char bana sakte hai

            // ab agar ye range valid hai means current char can be replaced and ans can be made
            if(leftfree<=rtfree) return true;

            // nai hai toh agle char ko try karo 
        }

        // we here means kuch nai kar sakte
        return false;
    }
};